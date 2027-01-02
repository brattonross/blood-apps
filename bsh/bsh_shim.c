#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

#define BSH_MAX_JOBS 32
#define BSH_MAX_REDIRS 16

static struct termios g_orig;
static int g_have_tty = 0;
static int g_raw = 0;
static pid_t g_shell_pgid = 0;

typedef struct {
    int used;
    int stopped;
    int disowned;
    pid_t pgid;
    pid_t last_pid;
    int remaining;
    int status;
    long seq;
    char label[256];
} BshJob;

static BshJob g_jobs[BSH_MAX_JOBS];
static int g_last_job_id = 0;
static long g_next_seq = 0;
static volatile sig_atomic_t g_winch = 0;
static volatile sig_atomic_t g_chld = 0;

static void bsh_on_winch(int sig) {
    (void)sig;
    g_winch = 1;
}

static void bsh_on_chld(int sig) {
    (void)sig;
    g_chld = 1;
}

static void bsh_raw_from_orig(struct termios *out) {
    struct termios raw = g_orig;
    raw.c_iflag &= (tcflag_t)~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= (tcflag_t)~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= (tcflag_t)~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    *out = raw;
}

static void bsh_apply_raw(void) {
    if (!g_have_tty || !g_raw) return;
    struct termios raw;
    bsh_raw_from_orig(&raw);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

static void bsh_use_cooked(void) {
    if (g_have_tty) tcsetattr(STDIN_FILENO, TCSANOW, &g_orig);
}

int bsh_init(void) {
    if (isatty(STDIN_FILENO)) {
        if (tcgetattr(STDIN_FILENO, &g_orig) == 0) {
            g_have_tty = 1;
            g_shell_pgid = getpgrp();
        }
        signal(SIGTSTP, SIG_IGN);
        signal(SIGTTIN, SIG_IGN);
        signal(SIGTTOU, SIG_IGN);
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = bsh_on_winch;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGWINCH, &sa, NULL);
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = bsh_on_chld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGCHLD, &sa, NULL);
    return 0;
}

int bsh_take_winch(void) {
    int v = g_winch ? 1 : 0;
    g_winch = 0;
    return v;
}

int bsh_self_path(uint8_t *buf, size_t len) {
    if (len == 0) return 0;
    char tmp[4096];
    ssize_t n = readlink("/proc/self/exe", tmp, sizeof(tmp) - 1);
    if (n <= 0) {
        buf[0] = 0;
        return 0;
    }
    tmp[n] = 0;
    if ((size_t)n >= len) n = (ssize_t)(len - 1);
    memcpy(buf, tmp, (size_t)n);
    buf[n] = 0;
    return (int)n;
}

int bsh_getpid(void) {
    return (int)getpid();
}

int bsh_is_tty(void) {
    return g_have_tty;
}

int bsh_is_raw(void) {
    return g_raw;
}

int bsh_cols(void) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) return (int)ws.ws_col;
    return 80;
}

int bsh_enter_raw(void) {
    if (!g_have_tty) return 0;
    g_raw = 1;
    bsh_apply_raw();
    return 0;
}

int bsh_leave_raw(void) {
    if (!g_have_tty) return 0;
    bsh_use_cooked();
    g_raw = 0;
    return 0;
}

int bsh_read_byte(void);

int bsh_read_byte_timeout(int ms) {
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;
    pfd.revents = 0;
    int rc;
    do {
        rc = poll(&pfd, 1, ms);
        if (rc < 0 && errno == EINTR && g_winch) return -2;
    } while (rc < 0 && errno == EINTR);
    if (rc < 0 && errno == EINTR && g_chld) {
        g_chld = 0;
        return -3;
    }
    if (rc <= 0) return -1;
    return bsh_read_byte();
}

int bsh_read_byte(void) {
    unsigned char c;
    for (;;) {
        if (g_winch) return -2;
        if (g_chld) {
            g_chld = 0;
            return -3;
        }
        ssize_t n = read(STDIN_FILENO, &c, 1);
        if (n == 1) return (int)c;
        if (n == 0) return -1;
        if (errno == EINTR) {
            if (g_winch) return -2;
            if (g_chld) {
                g_chld = 0;
                return -3;
            }
            continue;
        }
        return -1;
    }
}

int bsh_write(int fd, const uint8_t *buf, size_t len) {
    size_t off = 0;
    while (off < len) {
        ssize_t n = write(fd, buf + off, len - off);
        if (n > 0) off += (size_t)n;
        else if (n < 0 && errno == EINTR) continue;
        else return -1;
    }
    return 0;
}

static char *bsh_copy_bytes(const uint8_t *buf, size_t len) {
    char *p = malloc(len + 1);
    if (!p) return NULL;
    if (len) memcpy(p, buf, len);
    p[len] = 0;
    return p;
}

int bsh_history_append(const uint8_t *path, size_t plen, const uint8_t *line, size_t llen) {
    char *p = bsh_copy_bytes(path, plen);
    if (!p) return -1;
    int fd = open(p, O_WRONLY | O_CREAT | O_APPEND, 0600);
    int e = errno;
    free(p);
    if (fd < 0) {
        errno = e;
        return -1;
    }
    struct flock fl;
    memset(&fl, 0, sizeof(fl));
    fl.l_type = F_WRLCK;
    fl.l_whence = SEEK_SET;
    while (fcntl(fd, F_SETLKW, &fl) < 0 && errno == EINTR) {}
    int ok = 1;
    size_t off = 0;
    while (off < llen) {
        ssize_t n = write(fd, line + off, llen - off);
        if (n > 0) off += (size_t)n;
        else if (n < 0 && errno == EINTR) continue;
        else { ok = 0; break; }
    }
    if (ok) {
        char nl = '\n';
        while (write(fd, &nl, 1) < 0 && errno == EINTR) {}
    }
    fl.l_type = F_UNLCK;
    fcntl(fd, F_SETLK, &fl);
    close(fd);
    return ok ? (int)(llen + 1) : -1;
}

int bsh_chdir(const uint8_t *path, size_t len) {
    char *p = bsh_copy_bytes(path, len);
    if (!p) return -1;
    int rc = chdir(p);
    int e = errno;
    free(p);
    errno = e;
    return rc;
}

int bsh_is_dir(const uint8_t *path, size_t len) {
    char *p = bsh_copy_bytes(path, len);
    if (!p) return 0;
    struct stat st;
    int ok = (stat(p, &st) == 0 && S_ISDIR(st.st_mode)) ? 1 : 0;
    free(p);
    return ok;
}

int bsh_setenv(const uint8_t *name, size_t nlen, const uint8_t *val, size_t vlen) {
    char *n = bsh_copy_bytes(name, nlen);
    char *v = bsh_copy_bytes(val, vlen);
    if (!n || !v) {
        free(n);
        free(v);
        return -1;
    }
    int rc = setenv(n, v, 1);
    free(n);
    free(v);
    return rc;
}

int bsh_unsetenv(const uint8_t *name, size_t nlen) {
    char *n = bsh_copy_bytes(name, nlen);
    if (!n) return -1;
    int rc = unsetenv(n);
    free(n);
    return rc;
}

static void bsh_child_defaults(void) {
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
    signal(SIGTSTP, SIG_DFL);
    signal(SIGTTIN, SIG_DFL);
    signal(SIGTTOU, SIG_DFL);
    signal(SIGCHLD, SIG_DFL);
    signal(SIGWINCH, SIG_DFL);
}

static int bsh_status_code(int status) {
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    if (WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    if (WIFSTOPPED(status)) return 128 + WSTOPSIG(status);
    return 1;
}

typedef struct {
    char *path;
    uint8_t kind;
} BshRedir;

typedef struct {
    char **argv;
    int argc;
    BshRedir redirs[BSH_MAX_REDIRS];
    int nredirs;
} BshStage;

typedef struct {
    int nstages;
    BshStage *stages;
} BshPlan;

typedef struct {
    uint32_t words;
} BshU32;

static int bsh_read_u32(const uint8_t *buf, size_t len, size_t *off, uint32_t *out) {
    if (*off + 4 > len) return -1;
    uint32_t v = (uint32_t)buf[*off] | ((uint32_t)buf[*off + 1] << 8) |
                 ((uint32_t)buf[*off + 2] << 16) | ((uint32_t)buf[*off + 3] << 24);
    *off += 4;
    *out = v;
    return 0;
}

static char *bsh_read_str(const uint8_t *buf, size_t len, size_t *off) {
    uint32_t n = 0;
    if (bsh_read_u32(buf, len, off, &n) != 0) return NULL;
    if (*off + n > len) return NULL;
    char *s = malloc((size_t)n + 1);
    if (!s) return NULL;
    if (n) memcpy(s, buf + *off, n);
    s[n] = 0;
    *off += n;
    return s;
}

static void bsh_plan_free(BshPlan *plan) {
    if (!plan->stages) return;
    for (int i = 0; i < plan->nstages; i++) {
        BshStage *st = &plan->stages[i];
        if (st->argv) {
            for (int j = 0; j < st->argc; j++) free(st->argv[j]);
            free(st->argv);
        }
        for (int j = 0; j < st->nredirs; j++) free(st->redirs[j].path);
    }
    free(plan->stages);
    plan->stages = NULL;
    plan->nstages = 0;
}

static int bsh_plan_parse(const uint8_t *buf, size_t len, BshPlan *plan) {
    memset(plan, 0, sizeof(*plan));
    size_t off = 0;
    uint32_t nstages = 0;
    if (bsh_read_u32(buf, len, &off, &nstages) != 0 || nstages == 0 || nstages > 64) return -1;
    plan->stages = calloc(nstages, sizeof(BshStage));
    if (!plan->stages) return -1;
    plan->nstages = (int)nstages;
    for (uint32_t i = 0; i < nstages; i++) {
        BshStage *st = &plan->stages[i];
        uint32_t nwords = 0;
        if (bsh_read_u32(buf, len, &off, &nwords) != 0 || nwords > 4096) {
            bsh_plan_free(plan);
            return -1;
        }
        st->argv = calloc((size_t)nwords + 1, sizeof(char *));
        if (!st->argv) {
            bsh_plan_free(plan);
            return -1;
        }
        for (uint32_t j = 0; j < nwords; j++) {
            char *s = bsh_read_str(buf, len, &off);
            if (!s) {
                bsh_plan_free(plan);
                return -1;
            }
            st->argv[j] = s;
            st->argc = (int)j + 1;
        }
        uint32_t nredirs = 0;
        if (bsh_read_u32(buf, len, &off, &nredirs) != 0 || nredirs > BSH_MAX_REDIRS) {
            bsh_plan_free(plan);
            return -1;
        }
        for (uint32_t j = 0; j < nredirs; j++) {
            if (off >= len) {
                bsh_plan_free(plan);
                return -1;
            }
            uint8_t kind = buf[off++];
            char *path = bsh_read_str(buf, len, &off);
            if (!path) {
                bsh_plan_free(plan);
                return -1;
            }
            st->redirs[st->nredirs].kind = kind;
            st->redirs[st->nredirs].path = path;
            st->nredirs++;
        }
    }
    return 0;
}

static int bsh_find_free_job(void) {
    for (int i = 0; i < BSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used) return i;
    }
    return -1;
}

static void bsh_clear_job(int idx) {
    memset(&g_jobs[idx], 0, sizeof(g_jobs[idx]));
}

static int bsh_pick_current_job(void) {
    int best = -1;
    long best_seq = -1;
    for (int i = 0; i < BSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used || g_jobs[i].disowned) continue;
        if (g_jobs[i].seq > best_seq) {
            best = i;
            best_seq = g_jobs[i].seq;
        }
    }
    return best;
}

static int bsh_pick_previous_job(void) {
    int cur = bsh_pick_current_job();
    int best = -1;
    long best_seq = -1;
    for (int i = 0; i < BSH_MAX_JOBS; i++) {
        if (i == cur || !g_jobs[i].used || g_jobs[i].disowned) continue;
        if (g_jobs[i].seq > best_seq) {
            best = i;
            best_seq = g_jobs[i].seq;
        }
    }
    return best;
}

static int bsh_resolve_job(int id) {
    if (id == 0) return bsh_pick_current_job();
    if (id == -1) return bsh_pick_previous_job();
    if (id > 0 && id <= BSH_MAX_JOBS) {
        int idx = id - 1;
        if (g_jobs[idx].used && !g_jobs[idx].disowned) return idx;
    }
    return -1;
}

int bsh_reap_jobs(void) {
    int notified = 0;
    for (int i = 0; i < BSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used) continue;
        if (g_jobs[i].stopped) continue;
        for (;;) {
            int st = 0;
            pid_t w = waitpid(-g_jobs[i].pgid, &st, WNOHANG);
            if (w > 0) {
                g_jobs[i].status = bsh_status_code(st);
                if (g_jobs[i].remaining > 0) g_jobs[i].remaining--;
                if (g_jobs[i].remaining <= 0) {
                    if (!g_jobs[i].disowned) {
                        dprintf(STDOUT_FILENO, g_raw ? "[%d]+ Done %s\r\n" : "[%d]+ Done %s\n", i + 1, g_jobs[i].label);
                        notified++;
                    }
                    bsh_clear_job(i);
                    break;
                }
            } else if (w == 0) {
                break;
            } else {
                if (errno == EINTR) continue;
                bsh_clear_job(i);
                break;
            }
        }
    }
    return notified;
}

static void bsh_apply_redirs(BshStage *st) {
    for (int i = 0; i < st->nredirs; i++) {
        uint8_t kind = st->redirs[i].kind;
        const char *path = st->redirs[i].path;
        if (kind == 6) {
            dup2(STDOUT_FILENO, STDERR_FILENO);
            continue;
        }
        int flags = O_RDONLY;
        if (kind == 0) flags = O_RDONLY;
        else if (kind == 1 || kind == 3 || kind == 5) flags = O_WRONLY | O_CREAT | O_TRUNC;
        else if (kind == 2 || kind == 4) flags = O_WRONLY | O_CREAT | O_APPEND;
        int fd = open(path, flags, 0644);
        if (fd < 0) {
            dprintf(STDERR_FILENO, "bsh: %s: %s\n", path, strerror(errno));
            _exit(1);
        }
        int target = 1;
        if (kind == 0) target = 0;
        else if (kind == 3 || kind == 4) target = 2;
        if (dup2(fd, target) < 0) {
            dprintf(STDERR_FILENO, "bsh: %s: %s\n", path, strerror(errno));
            _exit(1);
        }
        if (kind == 5) dup2(fd, STDERR_FILENO);
        if (fd != target && fd != 2) close(fd);
    }
}

static int bsh_store_job(pid_t pgid, pid_t last_pid, int remaining, int stopped, int status, const uint8_t *label, size_t label_len) {
    int idx = bsh_find_free_job();
    if (idx < 0) return 0;
    BshJob *job = &g_jobs[idx];
    memset(job, 0, sizeof(*job));
    job->used = 1;
    job->stopped = stopped;
    job->pgid = pgid;
    job->last_pid = last_pid;
    job->remaining = remaining;
    job->status = status;
    job->seq = ++g_next_seq;
    if (label && label_len) {
        size_t n = label_len;
        if (n >= sizeof(job->label)) n = sizeof(job->label) - 1;
        memcpy(job->label, label, n);
        job->label[n] = 0;
    }
    g_last_job_id = idx + 1;
    return idx + 1;
}

int bsh_last_job_id(void) {
    return g_last_job_id;
}

int bsh_run_pipeline(const uint8_t *blob, size_t len, int background, const uint8_t *label, size_t label_len) {
    BshPlan plan;
    if (bsh_plan_parse(blob, len, &plan) != 0) return 127;
    int n = plan.nstages;
    for (int i = 0; i < n; i++) {
        if (plan.stages[i].argc == 0 && plan.stages[i].nredirs == 0) {
            bsh_plan_free(&plan);
            return 0;
        }
    }
    bsh_use_cooked();
    int (*pipes)[2] = calloc((size_t)n, sizeof(int[2]));
    pid_t *pids = calloc((size_t)n, sizeof(pid_t));
    if (!pipes || !pids) {
        free(pipes);
        free(pids);
        bsh_plan_free(&plan);
        bsh_apply_raw();
        return 127;
    }
    for (int i = 0; i < n; i++) {
        pipes[i][0] = -1;
        pipes[i][1] = -1;
        pids[i] = -1;
    }
    int pipe_ok = 1;
    for (int i = 0; i < n - 1; i++) {
        if (pipe(pipes[i]) != 0) {
            pipe_ok = 0;
            break;
        }
    }
    pid_t pgid = 0;
    if (pipe_ok) {
        for (int i = 0; i < n; i++) {
            BshStage *st = &plan.stages[i];
            pid_t pid = fork();
            if (pid == 0) {
                bsh_child_defaults();
                if (i == 0) setpgid(0, 0);
                else setpgid(0, pgid);
                if (i > 0) dup2(pipes[i - 1][0], STDIN_FILENO);
                if (i < n - 1) dup2(pipes[i][1], STDOUT_FILENO);
                bsh_apply_redirs(st);
                for (int j = 0; j < n - 1; j++) {
                    if (pipes[j][0] >= 0) close(pipes[j][0]);
                    if (pipes[j][1] >= 0) close(pipes[j][1]);
                }
                if (st->argc == 0) _exit(0);
                execvp(st->argv[0], st->argv);
                int e = errno;
                dprintf(STDERR_FILENO, "bsh: %s: %s\n", st->argv[0], strerror(e));
                _exit(e == ENOENT ? 127 : 126);
            }
            if (pid < 0) {
                pids[i] = -1;
                continue;
            }
            if (i == 0) pgid = pid;
            setpgid(pid, pgid);
            pids[i] = pid;
        }
    }
    for (int i = 0; i < n - 1; i++) {
        if (pipes[i][0] >= 0) close(pipes[i][0]);
        if (pipes[i][1] >= 0) close(pipes[i][1]);
    }
    free(pipes);
    bsh_plan_free(&plan);
    int result = 127;
    if (pgid > 0) {
        if (background) {
            if (g_have_tty) {
                tcsetpgrp(STDIN_FILENO, g_shell_pgid);
            }
            int count = 0;
            for (int i = 0; i < n; i++) if (pids[i] > 0) count++;
            if (count <= 0) count = 1;
            int job_id = bsh_store_job(pgid, pids[n - 1], count, 0, 0, label, label_len);
            if (job_id > 0) {
                dprintf(STDOUT_FILENO, g_raw ? "[%d] %d\r\n" : "[%d] %d\n", job_id, (int)pids[n - 1]);
            }
            result = 0;
        } else {
            if (g_have_tty) tcsetpgrp(STDIN_FILENO, pgid);
            int remaining = 0;
            for (int i = 0; i < n; i++) if (pids[i] > 0) remaining++;
            if (remaining <= 0) remaining = 1;
            int last_status = 0;
            int stopped = 0;
            int stop_status = 0;
            pid_t last_pid = pids[n - 1];
            while (remaining > 0) {
                int st = 0;
                pid_t w = waitpid(-pgid, &st, WUNTRACED);
                if (w < 0) {
                    if (errno == EINTR) continue;
                    if (errno == ECHILD) remaining = 0;
                    break;
                }
                if (WIFSTOPPED(st)) {
                    stopped = 1;
                    stop_status = bsh_status_code(st);
                    for (;;) {
                        int st2 = 0;
                        pid_t w2 = waitpid(-pgid, &st2, WNOHANG | WUNTRACED);
                        if (w2 <= 0) break;
                        if (!WIFSTOPPED(st2)) {
                            remaining--;
                            if (w2 == last_pid) last_status = bsh_status_code(st2);
                        }
                    }
                    break;
                }
                remaining--;
                if (w == last_pid) last_status = bsh_status_code(st);
            }
            result = last_status;
            if (stopped) {
                int job_id = bsh_store_job(pgid, last_pid, remaining > 0 ? remaining : 1, 1, stop_status, label, label_len);
                if (job_id > 0) {
                    dprintf(STDOUT_FILENO, g_raw ? "[%d]+ Stopped %s\r\n" : "[%d]+ Stopped %s\n", job_id, g_jobs[job_id - 1].label);
                }
                result = stop_status;
            }
            if (g_have_tty) tcsetpgrp(STDIN_FILENO, g_shell_pgid);
        }
    } else {
        if (g_have_tty) tcsetpgrp(STDIN_FILENO, g_shell_pgid);
    }
    free(pids);
    bsh_apply_raw();
    return result;
}

int bsh_spawn_detached(const uint8_t *blob, size_t len) {
    if (len == 0) return -1;
    char *data = malloc(len + 1);
    if (!data) return -1;
    memcpy(data, blob, len);
    data[len] = 0;
    int count = 0;
    for (size_t i = 0; i < len; i++) if (data[i] == 0) count++;
    if (data[len - 1] != 0) count++;
    char **argv = calloc((size_t)count + 2, sizeof(char *));
    if (!argv) {
        free(data);
        return -1;
    }
    int argc = 0;
    size_t start = 0;
    for (size_t i = 0; i < len; i++) {
        if (data[i] == 0) {
            argv[argc++] = data + start;
            start = i + 1;
        }
    }
    if (data[len - 1] != 0) argv[argc++] = data + start;
    argv[argc] = NULL;
    if (argc == 0) {
        free(argv);
        free(data);
        return -1;
    }
    pid_t pid = fork();
    if (pid == 0) {
        setsid();
        bsh_child_defaults();
        pid_t grand = fork();
        if (grand == 0) {
            int devnull = open("/dev/null", O_RDWR);
            if (devnull >= 0) {
                dup2(devnull, STDIN_FILENO);
                dup2(devnull, STDOUT_FILENO);
                dup2(devnull, STDERR_FILENO);
                if (devnull > 2) close(devnull);
            }
            execvp(argv[0], argv);
            _exit(127);
        }
        _exit(0);
    }
    if (pid > 0) {
        int stt;
        while (waitpid(pid, &stt, 0) < 0 && errno == EINTR) {}
    }
    free(argv);
    free(data);
    return 0;
}

static int bsh_wait_job(int idx) {
    BshJob *job = &g_jobs[idx];
    bsh_use_cooked();
    if (g_have_tty) tcsetpgrp(STDIN_FILENO, job->pgid);
    kill(-job->pgid, SIGCONT);
    job->stopped = 0;
    job->seq = ++g_next_seq;
    int last_status = job->status;
    int stopped = 0;
    int stop_status = 0;
    while (job->remaining > 0) {
        int st = 0;
        pid_t w = waitpid(-job->pgid, &st, WUNTRACED);
        if (w < 0) {
            if (errno == EINTR) continue;
            if (errno == ECHILD) job->remaining = 0;
            break;
        }
        if (WIFSTOPPED(st)) {
            stopped = 1;
            stop_status = bsh_status_code(st);
            for (;;) {
                int st2 = 0;
                pid_t w2 = waitpid(-job->pgid, &st2, WNOHANG | WUNTRACED);
                if (w2 <= 0) break;
                if (!WIFSTOPPED(st2)) {
                    job->remaining--;
                    if (w2 == job->last_pid) last_status = bsh_status_code(st2);
                }
            }
            job->status = last_status;
            break;
        }
        job->remaining--;
        if (w == job->last_pid) last_status = bsh_status_code(st);
    }
    job->status = last_status;
    if (stopped) {
        job->stopped = 1;
        job->status = stop_status;
        dprintf(STDOUT_FILENO, g_raw ? "[%d]+ Stopped %s\r\n" : "[%d]+ Stopped %s\n", idx + 1, job->label);
    }
    if (g_have_tty) tcsetpgrp(STDIN_FILENO, g_shell_pgid);
    bsh_apply_raw();
    if (!stopped && job->remaining <= 0) {
        bsh_clear_job(idx);
    }
    return stopped ? stop_status : last_status;
}

int bsh_wait_jobs(int id) {
    int last = 0;
    int start = 0;
    int end = BSH_MAX_JOBS;
    if (id != 0) {
        int idx = bsh_resolve_job(id);
        if (idx < 0) return -1;
        start = idx;
        end = idx + 1;
    }
    for (int i = start; i < end; i++) {
        if (!g_jobs[i].used) continue;
        if (g_jobs[i].stopped) continue;
        BshJob *job = &g_jobs[i];
        while (job->remaining > 0) {
            int st = 0;
            pid_t w = waitpid(-job->pgid, &st, WUNTRACED);
            if (w < 0) {
                if (errno == EINTR) continue;
                if (errno == ECHILD) job->remaining = 0;
                break;
            }
            if (WIFSTOPPED(st)) {
                job->stopped = 1;
                job->status = bsh_status_code(st);
                last = job->status;
                break;
            }
            job->remaining--;
            job->status = bsh_status_code(st);
            if (w == job->last_pid || job->remaining == 0) last = job->status;
        }
        if (job->remaining <= 0) {
            if (!job->disowned) {
                dprintf(STDOUT_FILENO, g_raw ? "[%d]+ Done %s\r\n" : "[%d]+ Done %s\n", i + 1, job->label);
            }
            bsh_clear_job(i);
        }
    }
    return last;
}

int bsh_print_jobs(void) {
    bsh_reap_jobs();
    for (int i = 0; i < BSH_MAX_JOBS; i++) {
        if (!g_jobs[i].used || g_jobs[i].disowned) continue;
        const char *state = g_jobs[i].stopped ? "Stopped" : "Running";
        dprintf(STDOUT_FILENO, g_raw ? "[%d] %s %s\r\n" : "[%d] %s %s\n", i + 1, state, g_jobs[i].label);
    }
    return 0;
}

int bsh_job_fg(int id) {
    int idx = bsh_resolve_job(id);
    if (idx < 0) return -1;
    return bsh_wait_job(idx);
}

int bsh_job_bg(int id) {
    int idx = bsh_resolve_job(id);
    if (idx < 0) return -1;
    int was_stopped = g_jobs[idx].stopped;
    g_jobs[idx].stopped = 0;
    g_jobs[idx].seq = ++g_next_seq;
    if (g_have_tty) tcsetpgrp(STDIN_FILENO, g_shell_pgid);
    kill(-g_jobs[idx].pgid, SIGCONT);
    if (was_stopped) {
        dprintf(STDOUT_FILENO, g_raw ? "[%d]+ %s &\r\n" : "[%d]+ %s &\n", idx + 1, g_jobs[idx].label);
    }
    return 0;
}

int bsh_job_disown(int id) {
    int idx = bsh_resolve_job(id);
    if (idx < 0) return -1;
    g_jobs[idx].disowned = 1;
    return 0;
}

int bsh_stopped_pid(void) {
    for (int i = BSH_MAX_JOBS - 1; i >= 0; i--) {
        if (g_jobs[i].used && g_jobs[i].stopped && !g_jobs[i].disowned) return (int)g_jobs[i].pgid;
    }
    return 0;
}

int bsh_fg(void) {
    return bsh_job_fg(0);
}
