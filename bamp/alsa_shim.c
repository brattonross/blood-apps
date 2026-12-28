#define _POSIX_C_SOURCE 200809L
#include <alsa/asoundlib.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    snd_pcm_t *pcm;
    size_t frame_bytes;
} BplayPcm;

static void bplay_err(char *err, size_t cap, const char *msg) {
    if (err == NULL || cap == 0) return;
    if (msg == NULL) msg = "unknown ALSA error";
    snprintf(err, cap, "%s", msg);
}

void *bplay_pcm_open(const unsigned char *name, size_t name_len,
                     unsigned int rate, unsigned int channels,
                     unsigned int bits, unsigned int latency_us,
                     char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    char dev[256];
    if (name == NULL || name_len == 0 || name_len >= sizeof dev) {
        bplay_err(err, err_cap, "invalid ALSA device name");
        return NULL;
    }
    memcpy(dev, name, name_len);
    dev[name_len] = '\0';
    if (channels < 1 || channels > 2) {
        bplay_err(err, err_cap, "only mono and stereo are supported");
        return NULL;
    }
    if (bits != 16 && bits != 24) {
        bplay_err(err, err_cap, "only 16-bit and 24-bit PCM are supported");
        return NULL;
    }
    if (rate == 0 || rate > 384000) {
        bplay_err(err, err_cap, "sample rate out of range");
        return NULL;
    }

    snd_pcm_t *pcm = NULL;
    int rc = snd_pcm_open(&pcm, dev, SND_PCM_STREAM_PLAYBACK, 0);
    if (rc < 0) {
        bplay_err(err, err_cap, snd_strerror(rc));
        return NULL;
    }
    snd_pcm_format_t fmt = bits == 24 ? SND_PCM_FORMAT_S24_3LE : SND_PCM_FORMAT_S16_LE;
    rc = snd_pcm_set_params(pcm, fmt, SND_PCM_ACCESS_RW_INTERLEAVED, channels, rate, 1, latency_us);
    if (rc < 0) {
        bplay_err(err, err_cap, snd_strerror(rc));
        snd_pcm_close(pcm);
        return NULL;
    }
    BplayPcm *h = calloc(1, sizeof *h);
    if (h == NULL) {
        bplay_err(err, err_cap, "out of memory");
        snd_pcm_close(pcm);
        return NULL;
    }
    h->pcm = pcm;
    h->frame_bytes = (size_t)channels * (size_t)(bits / 8);
    return h;
}

int bplay_pcm_write(void *handle, const unsigned char *data, size_t len,
                    char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    if (handle == NULL) {
        bplay_err(err, err_cap, "closed ALSA handle");
        return -EINVAL;
    }
    BplayPcm *h = handle;
    if (h->frame_bytes == 0 || len % h->frame_bytes != 0) {
        bplay_err(err, err_cap, "PCM length is not a whole number of frames");
        return -EINVAL;
    }
    size_t frames = len / h->frame_bytes;
    size_t offset = 0;
    while (frames > 0) {
        snd_pcm_sframes_t written = snd_pcm_writei(h->pcm, data + offset, frames);
        if (written < 0) {
            int rc = snd_pcm_recover(h->pcm, (int)written, 1);
            if (rc < 0) {
                bplay_err(err, err_cap, snd_strerror(rc));
                return rc;
            }
            continue;
        }
        if (written == 0) {
            snd_pcm_wait(h->pcm, 100);
            continue;
        }
        frames -= (size_t)written;
        offset += (size_t)written * h->frame_bytes;
    }
    return 0;
}

int bplay_pcm_drain(void *handle, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    if (handle == NULL) {
        bplay_err(err, err_cap, "closed ALSA handle");
        return -EINVAL;
    }
    BplayPcm *h = handle;
    snd_pcm_state_t state = snd_pcm_state(h->pcm);
    if (state != SND_PCM_STATE_RUNNING && state != SND_PCM_STATE_PAUSED &&
        state != SND_PCM_STATE_DRAINING) {
        return 0;
    }
    int rc = snd_pcm_drain(h->pcm);
    if (rc == -EAGAIN) {
        snd_pcm_nonblock(h->pcm, 0);
        rc = snd_pcm_drain(h->pcm);
        snd_pcm_nonblock(h->pcm, 1);
    }
    if (rc < 0) {
        bplay_err(err, err_cap, snd_strerror(rc));
        return rc;
    }
    return 0;
}

void bplay_pcm_close(void *handle) {
    if (handle == NULL) return;
    BplayPcm *h = handle;
    snd_pcm_close(h->pcm);
    free(h);
}

int bplay_pcm_set_nonblock(void *handle, int nonblock) {
    if (handle == NULL) return -EINVAL;
    BplayPcm *h = handle;
    return snd_pcm_nonblock(h->pcm, nonblock ? 1 : 0);
}

int64_t bplay_pcm_try_write(void *handle, const unsigned char *data, size_t len,
                            char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    if (handle == NULL) {
        bplay_err(err, err_cap, "closed ALSA handle");
        return -1;
    }
    BplayPcm *h = handle;
    if (h->frame_bytes == 0 || len % h->frame_bytes != 0) {
        bplay_err(err, err_cap, "PCM length is not a whole number of frames");
        return -1;
    }
    size_t frames = len / h->frame_bytes;
    if (frames == 0) return 0;
    snd_pcm_sframes_t n = snd_pcm_writei(h->pcm, data, frames);
    if (n < 0) {
        if (n == -EAGAIN) return 0;
        int rc = snd_pcm_recover(h->pcm, (int)n, 1);
        if (rc < 0) {
            bplay_err(err, err_cap, snd_strerror(rc));
            return -1;
        }
        n = snd_pcm_writei(h->pcm, data, frames);
        if (n < 0) {
            if (n == -EAGAIN) return 0;
            bplay_err(err, err_cap, snd_strerror((int)n));
            return -1;
        }
    }
    return (int64_t)n * (int64_t)h->frame_bytes;
}

int64_t bplay_pcm_delay_frames(void *handle) {
    if (handle == NULL) return -1;
    BplayPcm *h = handle;
    snd_pcm_state_t state = snd_pcm_state(h->pcm);
    if (state == SND_PCM_STATE_XRUN || state == SND_PCM_STATE_SUSPENDED ||
        state == SND_PCM_STATE_DISCONNECTED || state == SND_PCM_STATE_SETUP ||
        state == SND_PCM_STATE_PREPARED) {
        return 0;
    }
    snd_pcm_sframes_t delay = 0;
    int rc = snd_pcm_delay(h->pcm, &delay);
    if (rc < 0) return -1;
    return (int64_t)delay;
}

void bplay_pcm_flush(void *handle) {
    if (handle == NULL) return;
    BplayPcm *h = handle;
    snd_pcm_drop(h->pcm);
    snd_pcm_prepare(h->pcm);
}
