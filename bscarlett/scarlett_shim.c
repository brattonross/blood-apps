#define _POSIX_C_SOURCE 200809L
#include <alsa/asoundlib.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <strings.h>
#include <stdlib.h>
#include <string.h>

static void set_err(char *err, size_t cap, const char *fmt, ...) {
    if (err == NULL || cap == 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(err, cap, fmt, ap);
    va_end(ap);
}

static int open_ctl(const char *card, snd_ctl_t **ctl, char *err, size_t cap) {
    int rc = snd_ctl_open(ctl, card, 0);
    if (rc < 0) set_err(err, cap, "%s", snd_strerror(rc));
    return rc;
}

static int load_list(snd_ctl_t *ctl, snd_ctl_elem_list_t **out, char *err, size_t cap) {
    snd_ctl_elem_list_t *list = NULL;
    int rc = snd_ctl_elem_list_malloc(&list);
    if (rc < 0) {
        set_err(err, cap, "out of memory");
        return rc;
    }
    rc = snd_ctl_elem_list(ctl, list);
    if (rc < 0) {
        set_err(err, cap, "%s", snd_strerror(rc));
        snd_ctl_elem_list_free(list);
        return rc;
    }
    unsigned int count = snd_ctl_elem_list_get_count(list);
    if (count > 0) {
        rc = snd_ctl_elem_list_alloc_space(list, count);
        if (rc < 0) {
            set_err(err, cap, "out of memory");
            snd_ctl_elem_list_free(list);
            return rc;
        }
        rc = snd_ctl_elem_list(ctl, list);
        if (rc < 0) {
            set_err(err, cap, "%s", snd_strerror(rc));
            snd_ctl_elem_list_free(list);
            return rc;
        }
    }
    *out = list;
    return 0;
}

static int read_info(snd_ctl_t *ctl, unsigned int numid, snd_ctl_elem_info_t **out,
                     char *err, size_t cap) {
    snd_ctl_elem_info_t *info = NULL;
    int rc = snd_ctl_elem_info_malloc(&info);
    if (rc < 0) {
        set_err(err, cap, "out of memory");
        return rc;
    }
    snd_ctl_elem_info_set_numid(info, numid);
    rc = snd_ctl_elem_info(ctl, info);
    if (rc < 0) {
        set_err(err, cap, "%s", snd_strerror(rc));
        snd_ctl_elem_info_free(info);
        return rc;
    }
    *out = info;
    return 0;
}

static int read_value(snd_ctl_t *ctl, unsigned int numid, snd_ctl_elem_value_t **out,
                      char *err, size_t cap) {
    snd_ctl_elem_value_t *val = NULL;
    int rc = snd_ctl_elem_value_malloc(&val);
    if (rc < 0) {
        set_err(err, cap, "out of memory");
        return rc;
    }
    snd_ctl_elem_value_set_numid(val, numid);
    rc = snd_ctl_elem_read(ctl, val);
    if (rc < 0) {
        set_err(err, cap, "%s", snd_strerror(rc));
        snd_ctl_elem_value_free(val);
        return rc;
    }
    *out = val;
    return 0;
}

static const char *enum_item_name(snd_ctl_t *ctl, snd_ctl_elem_info_t *info, unsigned int idx) {
    unsigned int items = snd_ctl_elem_info_get_items(info);
    if (idx >= items) return NULL;
    snd_ctl_elem_info_set_item(info, idx);
    if (snd_ctl_elem_info(ctl, info) < 0) return NULL;
    return snd_ctl_elem_info_get_item_name(info);
}

static int format_value(snd_ctl_t *ctl, snd_ctl_elem_info_t *info, snd_ctl_elem_value_t *val,
                        char *out, size_t cap, char *err, size_t err_cap) {
    snd_ctl_elem_type_t type = snd_ctl_elem_info_get_type(info);
    unsigned int count = snd_ctl_elem_info_get_count(info);
    if (count == 0) count = 1;
    size_t len = 0;
    if (cap > 0) out[0] = '\0';
    for (unsigned int i = 0; i < count; i++) {
        char part[128];
        if (type == SND_CTL_ELEM_TYPE_INTEGER) {
            snprintf(part, sizeof part, "%ld", snd_ctl_elem_value_get_integer(val, i));
        } else if (type == SND_CTL_ELEM_TYPE_INTEGER64) {
            snprintf(part, sizeof part, "%lld", snd_ctl_elem_value_get_integer64(val, i));
        } else if (type == SND_CTL_ELEM_TYPE_BOOLEAN) {
            snprintf(part, sizeof part, "%s", snd_ctl_elem_value_get_boolean(val, i) ? "on" : "off");
        } else if (type == SND_CTL_ELEM_TYPE_ENUMERATED) {
            unsigned int idx = snd_ctl_elem_value_get_enumerated(val, i);
            const char *name = enum_item_name(ctl, info, idx);
            if (name != NULL) snprintf(part, sizeof part, "%s", name);
            else snprintf(part, sizeof part, "%u", idx);
        } else if (type == SND_CTL_ELEM_TYPE_BYTES) {
            snprintf(part, sizeof part, "<bytes>");
        } else if (type == SND_CTL_ELEM_TYPE_IEC958) {
            snprintf(part, sizeof part, "<iec958>");
        } else {
            snprintf(part, sizeof part, "<unknown>");
        }
        int need = snprintf(out + len, cap > len ? cap - len : 0, "%s%s", i == 0 ? "" : ",", part);
        if (need < 0) {
            set_err(err, err_cap, "format error");
            return -1;
        }
        if ((size_t)need >= (cap > len ? cap - len : 0)) {
            set_err(err, err_cap, "output buffer too small");
            return -1;
        }
        len += (size_t)need;
    }
    return 0;
}

int bsc_dump(const char *card, int writable_only, char *out, size_t cap, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    snd_ctl_t *ctl = NULL;
    if (open_ctl(card, &ctl, err, err_cap) < 0) return -1;
    snd_ctl_elem_list_t *list = NULL;
    if (load_list(ctl, &list, err, err_cap) < 0) {
        snd_ctl_close(ctl);
        return -1;
    }
    unsigned int count = snd_ctl_elem_list_get_count(list);
    size_t len = 0;
    if (cap > 0) out[0] = '\0';
    for (unsigned int i = 0; i < count; i++) {
        snd_ctl_elem_id_t *id = NULL;
        if (snd_ctl_elem_id_malloc(&id) < 0) {
            set_err(err, err_cap, "out of memory");
            snd_ctl_close(ctl);
            return -1;
        }
        snd_ctl_elem_list_get_id(list, i, id);
        unsigned int numid = snd_ctl_elem_id_get_numid(id);
        const char *name = snd_ctl_elem_id_get_name(id);
        snd_ctl_elem_info_t *info = NULL;
        if (read_info(ctl, numid, &info, err, err_cap) < 0) {
            snd_ctl_elem_id_free(id);
            continue;
        }
        if (!snd_ctl_elem_info_is_readable(info)) {
            snd_ctl_elem_info_free(info);
            snd_ctl_elem_id_free(id);
            continue;
        }
        if (writable_only && !snd_ctl_elem_info_is_writable(info)) {
            snd_ctl_elem_info_free(info);
            snd_ctl_elem_id_free(id);
            continue;
        }
        snd_ctl_elem_value_t *val = NULL;
        if (read_value(ctl, numid, &val, err, err_cap) < 0) {
            snd_ctl_elem_info_free(info);
            snd_ctl_elem_id_free(id);
            continue;
        }
        char vbuf[512];
        char ferr[128];
        if (format_value(ctl, info, val, vbuf, sizeof vbuf, ferr, sizeof ferr) == 0) {
            int need = snprintf(out + len, cap > len ? cap - len : 0, "%s\t%s\n", name, vbuf);
            if (need < 0 || (size_t)need >= (cap > len ? cap - len : 0)) {
                set_err(err, err_cap, "output buffer too small");
                snd_ctl_elem_value_free(val);
                snd_ctl_elem_info_free(info);
                snd_ctl_elem_id_free(id);
                snd_ctl_close(ctl);
                return -1;
            }
            len += (size_t)need;
        }
        snd_ctl_elem_value_free(val);
        snd_ctl_elem_info_free(info);
        snd_ctl_elem_id_free(id);
    }
    snd_ctl_close(ctl);
    return 0;
}

static int find_numid(snd_ctl_t *ctl, const char *name, unsigned int *out, char *err, size_t cap) {
    snd_ctl_elem_list_t *list = NULL;
    if (load_list(ctl, &list, err, cap) < 0) return -1;
    unsigned int count = snd_ctl_elem_list_get_count(list);
    int found = -1;
    for (unsigned int i = 0; i < count; i++) {
        snd_ctl_elem_id_t *id = NULL;
        if (snd_ctl_elem_id_malloc(&id) < 0) break;
        snd_ctl_elem_list_get_id(list, i, id);
        if (strcmp(snd_ctl_elem_id_get_name(id), name) == 0) {
            *out = snd_ctl_elem_id_get_numid(id);
            found = 0;
            snd_ctl_elem_id_free(id);
            break;
        }
        snd_ctl_elem_id_free(id);
    }
    if (found < 0) set_err(err, cap, "control not found: %s", name);
    return found;
}

int bsc_get(const char *card, const char *name, char *out, size_t cap, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    snd_ctl_t *ctl = NULL;
    if (open_ctl(card, &ctl, err, err_cap) < 0) return -1;
    unsigned int numid = 0;
    if (find_numid(ctl, name, &numid, err, err_cap) < 0) {
        snd_ctl_close(ctl);
        return -1;
    }
    snd_ctl_elem_info_t *info = NULL;
    if (read_info(ctl, numid, &info, err, err_cap) < 0) {
        snd_ctl_close(ctl);
        return -1;
    }
    snd_ctl_elem_value_t *val = NULL;
    if (read_value(ctl, numid, &val, err, err_cap) < 0) {
        snd_ctl_elem_info_free(info);
        snd_ctl_close(ctl);
        return -1;
    }
    int rc = format_value(ctl, info, val, out, cap, err, err_cap);
    snd_ctl_elem_value_free(val);
    snd_ctl_elem_info_free(info);
    snd_ctl_close(ctl);
    return rc;
}

static int parse_long(const char *s, long *out) {
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0') return -1;
    *out = v;
    return 0;
}

int bsc_set(const char *card, const char *name, const char *value, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    snd_ctl_t *ctl = NULL;
    if (open_ctl(card, &ctl, err, err_cap) < 0) return -1;
    unsigned int numid = 0;
    if (find_numid(ctl, name, &numid, err, err_cap) < 0) {
        snd_ctl_close(ctl);
        return -1;
    }
    snd_ctl_elem_info_t *info = NULL;
    if (read_info(ctl, numid, &info, err, err_cap) < 0) {
        snd_ctl_close(ctl);
        return -1;
    }
    if (!snd_ctl_elem_info_is_writable(info)) {
        set_err(err, err_cap, "control is not writable: %s", name);
        snd_ctl_elem_info_free(info);
        snd_ctl_close(ctl);
        return -1;
    }
    snd_ctl_elem_value_t *val = NULL;
    if (read_value(ctl, numid, &val, err, err_cap) < 0) {
        snd_ctl_elem_info_free(info);
        snd_ctl_close(ctl);
        return -1;
    }
    snd_ctl_elem_type_t type = snd_ctl_elem_info_get_type(info);
    unsigned int count = snd_ctl_elem_info_get_count(info);
    if (count == 0) count = 1;
    int rc = 0;
    if (type == SND_CTL_ELEM_TYPE_INTEGER) {
        long lv = 0;
        if (parse_long(value, &lv) < 0) {
            set_err(err, err_cap, "invalid integer: %s", value);
            rc = -1;
        } else if (lv < snd_ctl_elem_info_get_min(info) || lv > snd_ctl_elem_info_get_max(info)) {
            set_err(err, err_cap, "value out of range");
            rc = -1;
        } else {
            for (unsigned int i = 0; i < count; i++) snd_ctl_elem_value_set_integer(val, i, lv);
        }
    } else if (type == SND_CTL_ELEM_TYPE_INTEGER64) {
        char *end = NULL;
        errno = 0;
        long long lv = strtoll(value, &end, 10);
        if (errno != 0 || end == value || *end != '\0') {
            set_err(err, err_cap, "invalid integer: %s", value);
            rc = -1;
        } else if (lv < snd_ctl_elem_info_get_min64(info) || lv > snd_ctl_elem_info_get_max64(info)) {
            set_err(err, err_cap, "value out of range");
            rc = -1;
        } else {
            for (unsigned int i = 0; i < count; i++) snd_ctl_elem_value_set_integer64(val, i, lv);
        }
    } else if (type == SND_CTL_ELEM_TYPE_BOOLEAN) {
        long bv = -1;
        if (strcmp(value, "on") == 0 || strcmp(value, "1") == 0) bv = 1;
        else if (strcmp(value, "off") == 0 || strcmp(value, "0") == 0) bv = 0;
        if (bv < 0) {
            set_err(err, err_cap, "expected on or off");
            rc = -1;
        } else {
            for (unsigned int i = 0; i < count; i++) snd_ctl_elem_value_set_boolean(val, i, bv);
        }
    } else if (type == SND_CTL_ELEM_TYPE_ENUMERATED) {
        unsigned int items = snd_ctl_elem_info_get_items(info);
        int found = -1;
        long num = -1;
        if (parse_long(value, &num) == 0) {
            if (num >= 0 && (unsigned long)num < items) found = (int)num;
        }
        if (found < 0) {
            for (unsigned int i = 0; i < items; i++) {
                const char *item = enum_item_name(ctl, info, i);
                if (item != NULL && strcasecmp(item, value) == 0) {
                    found = (int)i;
                    break;
                }
            }
        }
        if (found < 0) {
            set_err(err, err_cap, "invalid choice: %s", value);
            rc = -1;
        } else {
            for (unsigned int i = 0; i < count; i++) snd_ctl_elem_value_set_enumerated(val, i, (unsigned int)found);
        }
    } else {
        set_err(err, err_cap, "unsupported control type");
        rc = -1;
    }
    if (rc == 0) {
        snd_ctl_elem_value_set_numid(val, numid);
        int wrc = snd_ctl_elem_write(ctl, val);
        if (wrc < 0) {
            set_err(err, err_cap, "%s", snd_strerror(wrc));
            rc = -1;
        }
    }
    snd_ctl_elem_value_free(val);
    snd_ctl_elem_info_free(info);
    snd_ctl_close(ctl);
    return rc;
}
