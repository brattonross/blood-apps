#define _POSIX_C_SOURCE 200809L
#include <pulse/error.h>
#include <pulse/pulseaudio.h>
#include <pulse/simple.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    pa_mainloop *ml;
    pa_context *ctx;
    char *sink;
    int done;
} SinkQuery;

static void set_err(char *err, size_t cap, const char *msg) {
    if (err == NULL || cap == 0) return;
    if (msg == NULL) msg = "unknown PulseAudio error";
    snprintf(err, cap, "%s", msg);
}

static void server_info_cb(pa_context *c, const pa_server_info *info, void *userdata) {
    (void)c;
    SinkQuery *q = userdata;
    if (info != NULL && info->default_sink_name != NULL) {
        q->sink = strdup(info->default_sink_name);
    }
    q->done = 1;
}

static char *default_sink_name(void) {
    SinkQuery q = {0};
    q.ml = pa_mainloop_new();
    if (q.ml == NULL) return NULL;
    q.ctx = pa_context_new(pa_mainloop_get_api(q.ml), "bcava");
    if (q.ctx == NULL) {
        pa_mainloop_free(q.ml);
        return NULL;
    }
    if (pa_context_connect(q.ctx, NULL, PA_CONTEXT_NOFLAGS, NULL) < 0) {
        pa_context_unref(q.ctx);
        pa_mainloop_free(q.ml);
        return NULL;
    }
    int ready = 0;
    for (int i = 0; i < 2000; i++) {
        pa_context_state_t st = pa_context_get_state(q.ctx);
        if (st == PA_CONTEXT_READY) {
            ready = 1;
            break;
        }
        if (!PA_CONTEXT_IS_GOOD(st)) break;
        if (pa_mainloop_iterate(q.ml, 1, NULL) < 0) break;
    }
    if (ready) {
        pa_operation *op = pa_context_get_server_info(q.ctx, server_info_cb, &q);
        if (op != NULL) {
            for (int i = 0; i < 2000 && !q.done; i++) {
                if (pa_mainloop_iterate(q.ml, 1, NULL) < 0) break;
            }
            pa_operation_unref(op);
        }
    }
    pa_context_disconnect(q.ctx);
    pa_context_unref(q.ctx);
    pa_mainloop_free(q.ml);
    return q.sink;
}

int bca_default_monitor(char *out, size_t cap, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    char *sink = default_sink_name();
    if (sink == NULL) {
        set_err(err, err_cap, "cannot determine the default PulseAudio/PipeWire sink");
        return -1;
    }
    int rc = snprintf(out, cap, "%s.monitor", sink);
    free(sink);
    if (rc < 0 || (size_t)rc >= cap) {
        set_err(err, err_cap, "monitor source name is too long");
        return -1;
    }
    return 0;
}

void *bca_open(const unsigned char *source, size_t source_len, unsigned int rate,
               char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    char monitor[512];
    if (source != NULL && source_len > 0) {
        if (source_len >= sizeof monitor) {
            set_err(err, err_cap, "source name is too long");
            return NULL;
        }
        memcpy(monitor, source, source_len);
        monitor[source_len] = '\0';
    } else {
        if (bca_default_monitor(monitor, sizeof monitor, err, err_cap) < 0) return NULL;
    }
    if (rate < 8000 || rate > 192000) {
        set_err(err, err_cap, "sample rate out of range");
        return NULL;
    }
    pa_sample_spec ss;
    ss.format = PA_SAMPLE_S16LE;
    ss.rate = rate;
    ss.channels = 1;
    pa_buffer_attr attr;
    attr.maxlength = (uint32_t)-1;
    attr.tlength = (uint32_t)-1;
    attr.prebuf = (uint32_t)-1;
    attr.minreq = (uint32_t)-1;
    attr.fragsize = 2048;
    int error = 0;
    pa_simple *s = pa_simple_new(NULL, "bcava", PA_STREAM_RECORD, monitor, "spectrum",
                                 &ss, NULL, &attr, &error);
    if (s == NULL) {
        set_err(err, err_cap, pa_strerror(error));
        return NULL;
    }
    return s;
}

int bca_read(void *handle, unsigned char *buf, size_t len, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    if (handle == NULL) return -1;
    int error = 0;
    if (pa_simple_read((pa_simple *)handle, buf, len, &error) < 0) {
        set_err(err, err_cap, pa_strerror(error));
        return -1;
    }
    return 0;
}

void bca_close(void *handle) {
    if (handle == NULL) return;
    int error = 0;
    pa_simple_flush((pa_simple *)handle, &error);
    pa_simple_free((pa_simple *)handle);
}
