#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <time.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <epoxy/egl.h>
#include <epoxy/gl.h>
#include <errno.h>
#include <math.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wlr-layer-shell-unstable-v1-client-protocol.h"

#define FRAME_US 42000

static int64_t now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000LL + (int64_t)(ts.tv_nsec / 1000LL);
}

typedef struct {
    struct wl_display *display;
    struct wl_registry *registry;
    struct wl_compositor *compositor;
    struct wl_surface *surface;
    struct zwlr_layer_shell_v1 *layer_shell;
    struct zwlr_layer_surface_v1 *layer_surface;
    struct wl_egl_window *egl_window;
    EGLDisplay egl_display;
    EGLConfig egl_config;
    EGLContext egl_context;
    EGLSurface egl_surface;
    int configured;
    int closed;
    int width;
    int height;
    int gl_ready;
    GLuint program_liquid;
    GLuint program_blit;
    GLuint vao;
    GLuint fbo;
    GLuint fbo_tex;
    int fbo_w;
    int fbo_h;
    GLint u_res;
    GLint u_time;
    GLint u_bg;
    GLint u_bg_dim;
    GLint u_surface;
    GLint u_accent;
    GLint u_accent_text;
    GLint u_energy;
    GLint u_pulse;
    GLint u_seed;
    GLint u_ripple_alpha;
    GLint u_ripple_radius;
    GLint u_ripple_center;
    GLint u_tex;
    float ripple_alpha;
    float ripple_radius;
    float ripple_rx;
    float ripple_ry;
    uint64_t rng;
    int frozen;
    int dirty;
    float cur_bg[3];
    float cur_bg_dim[3];
    float cur_surface[3];
    float cur_accent[3];
    float cur_accent_text[3];
    float tgt_bg[3];
    float tgt_bg_dim[3];
    float tgt_surface[3];
    float tgt_accent[3];
    float tgt_accent_text[3];
    float cur_energy;
    float cur_pulse;
    float tgt_energy;
    float tgt_pulse;
    float cur_seed;
    float tgt_seed;
    int seed_locked;
    double time_s;
    int64_t last_us;
    int64_t next_frame_us;
} InkField;

static const char *VS_SRC =
    "#version 300 es\n"
    "precision highp float;\n"
    "out vec2 v_uv;\n"
    "void main() {\n"
    "  vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));\n"
    "  v_uv = p;\n"
    "  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";

static const char *FS_LIQUID =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 v_uv;\n"
    "out vec4 frag;\n"
    "uniform vec2 u_res;\n"
    "uniform float u_time;\n"
    "uniform vec3 u_bg;\n"
    "uniform vec3 u_bg_dim;\n"
    "uniform vec3 u_surface;\n"
    "uniform vec3 u_accent;\n"
    "uniform vec3 u_accent_text;\n"
    "uniform float u_energy;\n"
    "uniform float u_pulse;\n"
    "uniform float u_seed;\n"
    "uniform float u_ripple_alpha;\n"
    "uniform float u_ripple_radius;\n"
    "uniform vec2 u_ripple_center;\n"
    "float hash21(vec2 p) {\n"
    "  p = fract(p * vec2(123.34, 456.21));\n"
    "  p += dot(p, p + 45.32);\n"
    "  return fract(p.x * p.y);\n"
    "}\n"
    "float vnoise(vec2 p) {\n"
    "  vec2 i = floor(p);\n"
    "  vec2 f = fract(p);\n"
    "  f = f * f * (3.0 - 2.0 * f);\n"
    "  float a = hash21(i);\n"
    "  float b = hash21(i + vec2(1.0, 0.0));\n"
    "  float c = hash21(i + vec2(0.0, 1.0));\n"
    "  float d = hash21(i + vec2(1.0, 1.0));\n"
    "  return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);\n"
    "}\n"
    "float fbm(vec2 p) {\n"
    "  float v = 0.0;\n"
    "  float a = 0.5;\n"
    "  mat2 rot = mat2(0.8, -0.6, 0.6, 0.8);\n"
    "  for (int i = 0; i < 3; i++) {\n"
    "    v += a * vnoise(p);\n"
    "    p = rot * p * 2.02;\n"
    "    a *= 0.42;\n"
    "  }\n"
    "  return v;\n"
    "}\n"
    "void main() {\n"
    "  vec2 uv = v_uv;\n"
    "  float aspect = u_res.x / max(u_res.y, 1.0);\n"
    "  vec2 p = (uv - 0.5) * vec2(aspect, 1.0) * 2.0;\n"
    "  float t = u_time * (0.014 + 0.005 * u_pulse) + u_seed * 0.001;\n"
    "  vec2 off = vec2(u_seed * 0.013, u_seed * 0.023);\n"
    "  vec2 s = p * 0.82 + off + vec2(0.05 * sin(t * 0.55 + 0.8), -0.18 * t);\n"
    "  float psi = fbm(s * 0.90 + vec2(0.0, t * 0.30));\n"
    "  float e = 0.075;\n"
    "  float psi_x = fbm((s + vec2(e, 0.0)) * 0.90 + vec2(0.0, t * 0.30));\n"
    "  float psi_y = fbm((s + vec2(0.0, e)) * 0.90 + vec2(0.0, t * 0.30));\n"
    "  vec2 curl = vec2(psi_y - psi, -(psi_x - psi)) / e;\n"
    "  vec2 w = s + curl * 0.38 + vec2(0.0, 0.10 * sin(t * 0.32));\n"
    "  float f = fbm(w);\n"
    "  float g = fbm(s * 1.15 + curl * 0.25 + vec2(3.7, 1.9) - vec2(0.0, t * 0.22));\n"
    "  float h = fbm(w * 1.06 + 1.4 * vec2(f - 0.5, g - 0.5) + vec2(7.3, 2.1) - vec2(0.0, t * 0.12));\n"
    "  float wash = smoothstep(0.22, 0.86, f);\n"
    "  float bloom = smoothstep(0.48, 0.96, f * 0.74 + g * 0.44 + 0.04);\n"
    "  float veil = smoothstep(0.42, 0.96, g * 0.82 + f * 0.26);\n"
    "  float deep = smoothstep(0.34, 0.92, g * 0.55 + h * 0.55);\n"
    "  vec3 pastel = mix(u_accent_text, vec3(1.0), 0.28);\n"
    "  float line_field = f * 0.60 + g * 0.42;\n"
    "  float wave_a = 0.5 + 0.5 * sin(line_field * 24.0 + 0.6 * h + t * 0.55);\n"
    "  float wave_b = 0.5 + 0.5 * sin((g * 0.70 + h * 0.45) * 20.0 + 1.3 - t * 0.42);\n"
    "  float line = max(pow(wave_a, 4.5), pow(wave_b, 5.5) * 0.60);\n"
    "  float glow = max(wave_a * wave_a, wave_b * wave_b * 0.55);\n"
    "  float haze = 0.5 + 0.5 * sin(line_field * 8.0 + 0.8 * h + t * 0.28);\n"
    "  vec3 col = mix(u_bg_dim, u_bg, clamp(0.34 + 0.44 * f + (uv.y - 0.5) * 0.16, 0.0, 1.0));\n"
    "  col = mix(col, u_surface, wash * (0.42 + 0.12 * u_energy));\n"
    "  col += u_accent * deep * (0.045 + 0.035 * u_energy);\n"
    "  col += u_accent * bloom * (0.075 + 0.050 * u_energy);\n"
    "  col += u_accent * wash * 0.030;\n"
    "  col += u_accent_text * veil * (0.050 + 0.035 * u_pulse);\n"
    "  vec3 dream = mix(u_surface, pastel, 0.28);\n"
    "  float hz = smoothstep(0.32, 0.95, haze) * (0.24 + 0.06 * u_energy);\n"
    "  col = mix(col, dream, hz);\n"
    "  float ot = u_time * (0.014 + 0.005 * u_pulse);\n"
    "  vec2 o1 = vec2(0.55 * sin(ot * 0.35 + 1.2), 0.30 * cos(ot * 0.28 + 0.4) - 0.25 * sin(ot * 0.20));\n"
    "  vec2 o2 = vec2(-0.65 * cos(ot * 0.24 + 0.7), 0.35 * sin(ot * 0.31 + 1.9));\n"
    "  vec2 dp1 = p - o1;\n"
    "  vec2 dp2 = p - o2;\n"
    "  float orb1 = exp(-dot(dp1, dp1) * 1.1);\n"
    "  float orb2 = exp(-dot(dp2, dp2) * 1.5);\n"
    "  col += pastel * ((orb1 * 0.060 + orb2 * 0.042) * (0.70 + 0.30 * u_pulse));\n"
    "  col += u_accent * glow * (0.075 + 0.030 * u_energy);\n"
    "  col += pastel * line * (0.075 + 0.030 * u_pulse);\n"
    "  vec2 rp = p - (u_ripple_center - 0.5) * vec2(aspect, 1.0) * 2.0;\n"
    "  float rr = length(rp);\n"
    "  float ring = smoothstep(0.085, 0.0, abs(rr - u_ripple_radius));\n"
    "  col += pastel * ring * u_ripple_alpha * 0.26;\n"
    "  float vig = smoothstep(1.55, 0.35, length((uv - 0.5) * vec2(1.0, 1.35)));\n"
    "  col *= mix(0.88, 1.0, vig);\n"
    "  col *= 0.94 + 0.06 * sin(u_time * 0.18 + u_seed * 0.01);\n"
    "  float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
    "  col += (ign - 0.5) * 0.012;\n"
    "  frag = vec4(max(col, vec3(0.0)), 1.0);\n"
    "}\n";

static const char *FS_BLIT =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 v_uv;\n"
    "out vec4 frag;\n"
    "uniform sampler2D u_tex;\n"
    "void main() {\n"
    "  frag = vec4(texture(u_tex, v_uv).rgb, 1.0);\n"
    "}\n";

static void unpack_color(unsigned int c, float out[3]) {
    out[0] = (float)((c >> 16) & 255u) / 255.0f;
    out[1] = (float)((c >> 8) & 255u) / 255.0f;
    out[2] = (float)(c & 255u) / 255.0f;
}

static void calm_surface(const float bg[3], unsigned int c, float out[3]) {
    float src[3];
    unpack_color(c, src);
    for (int i = 0; i < 3; i++) {
        out[i] = bg[i] + (src[i] - bg[i]) * 0.55f;
    }
}

static void calm_accent(unsigned int c, float out[3]) {
    unpack_color(c, out);
    float peak = out[0] > out[1] ? out[0] : out[1];
    if (out[2] > peak) peak = out[2];
    float scale = peak > 0.50f ? 0.50f / peak : 1.0f;
    for (int i = 0; i < 3; i++) {
        out[i] *= scale;
    }
}

static GLuint compile_shader(GLenum type, const char *src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        GLsizei n = 0;
        glGetShaderInfoLog(shader, sizeof log, &n, log);
        fprintf(stderr, "binkfield: shader compile failed: %s\n", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static GLuint link_program(const char *vs_src, const char *fs_src) {
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vs_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fs_src);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return 0;
    }
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        GLsizei n = 0;
        glGetProgramInfoLog(prog, sizeof log, &n, log);
        fprintf(stderr, "binkfield: program link failed: %s\n", log);
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

static void init_gl(InkField *f) {
    f->program_liquid = link_program(VS_SRC, FS_LIQUID);
    f->program_blit = link_program(VS_SRC, FS_BLIT);
    if (!f->program_liquid || !f->program_blit) return;
    glGenVertexArrays(1, &f->vao);
    glBindVertexArray(f->vao);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glUseProgram(f->program_liquid);
    f->u_res = glGetUniformLocation(f->program_liquid, "u_res");
    f->u_time = glGetUniformLocation(f->program_liquid, "u_time");
    f->u_bg = glGetUniformLocation(f->program_liquid, "u_bg");
    f->u_bg_dim = glGetUniformLocation(f->program_liquid, "u_bg_dim");
    f->u_surface = glGetUniformLocation(f->program_liquid, "u_surface");
    f->u_accent = glGetUniformLocation(f->program_liquid, "u_accent");
    f->u_accent_text = glGetUniformLocation(f->program_liquid, "u_accent_text");
    f->u_energy = glGetUniformLocation(f->program_liquid, "u_energy");
    f->u_pulse = glGetUniformLocation(f->program_liquid, "u_pulse");
    f->u_seed = glGetUniformLocation(f->program_liquid, "u_seed");
    f->u_ripple_alpha = glGetUniformLocation(f->program_liquid, "u_ripple_alpha");
    f->u_ripple_radius = glGetUniformLocation(f->program_liquid, "u_ripple_radius");
    f->u_ripple_center = glGetUniformLocation(f->program_liquid, "u_ripple_center");
    glUseProgram(f->program_blit);
    f->u_tex = glGetUniformLocation(f->program_blit, "u_tex");
    glUseProgram(0);
    f->gl_ready = 1;
    fprintf(stderr, "binkfield: GL ready (%s)\n", glGetString(GL_RENDERER));
}

static int ensure_fbo(InkField *f, int w, int h) {
    if (w < 8 || h < 8) return 0;
    int fw = w < 1024 ? w : 1024;
    int fh = (int)((double)fw * (double)h / (double)w + 0.5);
    if (fh < 8) fh = 8;
    if (f->fbo != 0 && f->fbo_w == fw && f->fbo_h == fh) return 1;
    if (f->fbo != 0) {
        glDeleteFramebuffers(1, &f->fbo);
        f->fbo = 0;
    }
    if (f->fbo_tex != 0) {
        glDeleteTextures(1, &f->fbo_tex);
        f->fbo_tex = 0;
    }
    glGenTextures(1, &f->fbo_tex);
    glBindTexture(GL_TEXTURE_2D, f->fbo_tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, fw, fh, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glGenFramebuffers(1, &f->fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, f->fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, f->fbo_tex, 0);
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "binkfield: framebuffer incomplete: 0x%x\n", status);
        glDeleteFramebuffers(1, &f->fbo);
        glDeleteTextures(1, &f->fbo_tex);
        f->fbo = 0;
        f->fbo_tex = 0;
        return 0;
    }
    f->fbo_w = fw;
    f->fbo_h = fh;
    return 1;
}

static int init_egl(InkField *f) {
    int w = f->width > 0 ? f->width : 3440;
    int h = f->height > 0 ? f->height : 1440;
    f->width = w;
    f->height = h;
    f->egl_display = eglGetDisplay((EGLNativeDisplayType)f->display);
    if (f->egl_display == EGL_NO_DISPLAY) {
        fprintf(stderr, "binkfield: no EGL display\n");
        return 0;
    }
    EGLint major = 0;
    EGLint minor = 0;
    if (!eglInitialize(f->egl_display, &major, &minor)) {
        fprintf(stderr, "binkfield: eglInitialize failed: 0x%x\n", eglGetError());
        return 0;
    }
    if (!eglBindAPI(EGL_OPENGL_ES_API)) {
        fprintf(stderr, "binkfield: eglBindAPI failed\n");
        return 0;
    }
    const EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 0,
        EGL_DEPTH_SIZE, 0,
        EGL_STENCIL_SIZE, 0,
        EGL_NONE
    };
    EGLint n_cfg = 0;
    if (!eglChooseConfig(f->egl_display, cfg_attribs, &f->egl_config, 1, &n_cfg) || n_cfg < 1) {
        fprintf(stderr, "binkfield: no EGL config\n");
        return 0;
    }
    f->egl_window = wl_egl_window_create(f->surface, w, h);
    if (!f->egl_window) {
        fprintf(stderr, "binkfield: wl_egl_window_create failed\n");
        return 0;
    }
    f->egl_surface = eglCreateWindowSurface(f->egl_display, f->egl_config, (EGLNativeWindowType)f->egl_window, NULL);
    if (f->egl_surface == EGL_NO_SURFACE) {
        fprintf(stderr, "binkfield: eglCreateWindowSurface failed: 0x%x\n", eglGetError());
        return 0;
    }
    const EGLint ctx_attribs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    f->egl_context = eglCreateContext(f->egl_display, f->egl_config, EGL_NO_CONTEXT, ctx_attribs);
    if (f->egl_context == EGL_NO_CONTEXT) {
        fprintf(stderr, "binkfield: eglCreateContext failed: 0x%x\n", eglGetError());
        return 0;
    }
    if (!eglMakeCurrent(f->egl_display, f->egl_surface, f->egl_surface, f->egl_context)) {
        fprintf(stderr, "binkfield: eglMakeCurrent failed: 0x%x\n", eglGetError());
        return 0;
    }
    eglSwapInterval(f->egl_display, 0);
    init_gl(f);
    if (!f->gl_ready) return 0;
    struct wl_region *opaque = wl_compositor_create_region(f->compositor);
    wl_region_add(opaque, 0, 0, w, h);
    wl_surface_set_opaque_region(f->surface, opaque);
    wl_region_destroy(opaque);
    return 1;
}

static int render_frame(InkField *f) {
    if (!f->gl_ready || f->egl_surface == EGL_NO_SURFACE) return 0;
    int64_t now = now_us();
    if (f->last_us == 0) f->last_us = now;
    float dt = (float)(now - f->last_us) / 1000000.0f;
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.25f) dt = 0.25f;
    f->last_us = now;
    if (f->frozen) {
        for (int i = 0; i < 3; i++) {
            f->cur_bg[i] = f->tgt_bg[i];
            f->cur_bg_dim[i] = f->tgt_bg_dim[i];
            f->cur_surface[i] = f->tgt_surface[i];
            f->cur_accent[i] = f->tgt_accent[i];
            f->cur_accent_text[i] = f->tgt_accent_text[i];
        }
        f->cur_energy = f->tgt_energy;
        f->cur_pulse = f->tgt_pulse;
        f->cur_seed = f->tgt_seed;
        f->ripple_alpha = 0.0f;
        f->dirty = 0;
    } else {
        f->time_s += (double)dt;
        float k = 1.0f - expf(-dt * 1.0f);
        for (int i = 0; i < 3; i++) {
            f->cur_bg[i] += (f->tgt_bg[i] - f->cur_bg[i]) * k;
            f->cur_bg_dim[i] += (f->tgt_bg_dim[i] - f->cur_bg_dim[i]) * k;
            f->cur_surface[i] += (f->tgt_surface[i] - f->cur_surface[i]) * k;
            f->cur_accent[i] += (f->tgt_accent[i] - f->cur_accent[i]) * k;
            f->cur_accent_text[i] += (f->tgt_accent_text[i] - f->cur_accent_text[i]) * k;
        }
        f->cur_energy += (f->tgt_energy - f->cur_energy) * k;
        f->cur_pulse += (f->tgt_pulse - f->cur_pulse) * k;
        f->cur_seed = f->tgt_seed;
        if (f->ripple_alpha > 0.001f) {
            f->ripple_radius += dt * 0.30f;
            f->ripple_alpha *= expf(-dt * 1.5f);
            if (f->ripple_alpha < 0.002f) f->ripple_alpha = 0.0f;
        }
    }
    int w = f->width;
    int h = f->height;
    if (!ensure_fbo(f, w, h)) return 0;
    if (!f->program_liquid || !f->program_blit) return 0;
    glBindFramebuffer(GL_FRAMEBUFFER, f->fbo);
    glViewport(0, 0, f->fbo_w, f->fbo_h);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glUseProgram(f->program_liquid);
    glUniform2f(f->u_res, (float)f->fbo_w, (float)f->fbo_h);
    glUniform1f(f->u_time, (float)f->time_s);
    glUniform3fv(f->u_bg, 1, f->cur_bg);
    glUniform3fv(f->u_bg_dim, 1, f->cur_bg_dim);
    glUniform3fv(f->u_surface, 1, f->cur_surface);
    glUniform3fv(f->u_accent, 1, f->cur_accent);
    glUniform3fv(f->u_accent_text, 1, f->cur_accent_text);
    glUniform1f(f->u_energy, f->cur_energy);
    glUniform1f(f->u_pulse, f->cur_pulse);
    glUniform1f(f->u_seed, f->cur_seed);
    glUniform1f(f->u_ripple_alpha, f->ripple_alpha);
    glUniform1f(f->u_ripple_radius, f->ripple_radius);
    glUniform2f(f->u_ripple_center, f->ripple_rx, f->ripple_ry);
    glBindVertexArray(f->vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, w, h);
    glUseProgram(f->program_blit);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, f->fbo_tex);
    glUniform1i(f->u_tex, 0);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);
    eglSwapBuffers(f->egl_display, f->egl_surface);
    return 1;
}

static void layer_configure(void *data, struct zwlr_layer_surface_v1 *surface, uint32_t serial, uint32_t width, uint32_t height) {
    InkField *f = data;
    zwlr_layer_surface_v1_ack_configure(surface, serial);
    int w = width > 0 ? (int)width : 3440;
    int h = height > 0 ? (int)height : 1440;
    if (w != f->width || h != f->height) {
        f->width = w;
        f->height = h;
        if (f->egl_window) wl_egl_window_resize(f->egl_window, w, h, 0, 0);
    }
    f->configured = 1;
}

static void layer_closed(void *data, struct zwlr_layer_surface_v1 *surface) {
    InkField *f = data;
    (void)surface;
    f->closed = 1;
}

static const struct zwlr_layer_surface_v1_listener layer_listener = {
    .configure = layer_configure,
    .closed = layer_closed,
};

static void reg_global(void *data, struct wl_registry *registry, uint32_t name, const char *interface, uint32_t version) {
    InkField *f = data;
    if (strcmp(interface, wl_compositor_interface.name) == 0) {
        uint32_t v = version < 4u ? version : 4u;
        f->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, v);
    } else if (strcmp(interface, zwlr_layer_shell_v1_interface.name) == 0) {
        uint32_t v = version < 4u ? version : 4u;
        f->layer_shell = wl_registry_bind(registry, name, &zwlr_layer_shell_v1_interface, v);
    }
}

static void reg_remove(void *data, struct wl_registry *registry, uint32_t name) {
    (void)data;
    (void)registry;
    (void)name;
}

static const struct wl_registry_listener registry_listener = {
    .global = reg_global,
    .global_remove = reg_remove,
};

static void wayland_pump(InkField *f, int timeout_ms) {
    struct wl_display *dpy = f->display;
    while (wl_display_prepare_read(dpy) != 0) {
        if (wl_display_dispatch_pending(dpy) < 0) {
            f->closed = 1;
            return;
        }
    }
    if (wl_display_flush(dpy) < 0 && errno != EAGAIN) {
        wl_display_cancel_read(dpy);
        f->closed = 1;
        return;
    }
    struct pollfd pfd;
    pfd.fd = wl_display_get_fd(dpy);
    pfd.events = POLLIN;
    pfd.revents = 0;
    int rc = poll(&pfd, 1, timeout_ms);
    if (rc > 0 && (pfd.revents & POLLIN)) {
        if (wl_display_read_events(dpy) < 0) {
            f->closed = 1;
            return;
        }
    } else {
        wl_display_cancel_read(dpy);
    }
    if (rc > 0 && (pfd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
        f->closed = 1;
        return;
    }
    if (wl_display_dispatch_pending(dpy) < 0) {
        f->closed = 1;
        return;
    }
    if (wl_display_get_error(dpy) != 0) {
        f->closed = 1;
    }
}

void *bw_create(void) {
    InkField *f = calloc(1, sizeof *f);
    if (!f) return NULL;
    unpack_color(0x0a0909u, f->cur_bg);
    unpack_color(0x120d0eu, f->cur_bg_dim);
    unpack_color(0x191012u, f->cur_surface);
    unpack_color(0xdc1f3au, f->cur_accent);
    unpack_color(0xff5e70u, f->cur_accent_text);
    memcpy(f->tgt_bg, f->cur_bg, sizeof f->cur_bg);
    memcpy(f->tgt_bg_dim, f->cur_bg_dim, sizeof f->cur_bg_dim);
    memcpy(f->tgt_surface, f->cur_surface, sizeof f->cur_surface);
    memcpy(f->tgt_accent, f->cur_accent, sizeof f->cur_accent);
    memcpy(f->tgt_accent_text, f->cur_accent_text, sizeof f->cur_accent_text);
    f->cur_energy = 0.30f;
    f->tgt_energy = 0.30f;
    f->cur_pulse = 0.30f;
    f->tgt_pulse = 0.30f;
    f->cur_seed = 17.0f;
    f->tgt_seed = 17.0f;
    f->seed_locked = 0;
    f->ripple_alpha = 0.0f;
    f->ripple_radius = 0.05f;
    f->ripple_rx = 0.5f;
    f->ripple_ry = 0.5f;
    f->rng = 0x9E3779B97F4A7C15ULL ^ (uint64_t)now_us();
    if (f->rng == 0) f->rng = 0x9E3779B97F4A7C15ULL;
    f->frozen = 0;
    f->dirty = 1;
    f->width = 3440;
    f->height = 1440;
    f->display = wl_display_connect(NULL);
    if (!f->display) {
        fprintf(stderr, "binkfield: cannot connect to Wayland\n");
        free(f);
        return NULL;
    }
    f->registry = wl_display_get_registry(f->display);
    wl_registry_add_listener(f->registry, &registry_listener, f);
    if (wl_display_roundtrip(f->display) < 0 || wl_display_roundtrip(f->display) < 0) {
        fprintf(stderr, "binkfield: Wayland registry roundtrip failed\n");
        wl_display_disconnect(f->display);
        free(f);
        return NULL;
    }
    if (!f->compositor || !f->layer_shell) {
        fprintf(stderr, "binkfield: compositor lacks wl_compositor or zwlr_layer_shell_v1\n");
        wl_display_disconnect(f->display);
        free(f);
        return NULL;
    }
    f->surface = wl_compositor_create_surface(f->compositor);
    f->layer_surface = zwlr_layer_shell_v1_get_layer_surface(
        f->layer_shell, f->surface, NULL, ZWLR_LAYER_SHELL_V1_LAYER_BOTTOM, "binkfield");
    zwlr_layer_surface_v1_add_listener(f->layer_surface, &layer_listener, f);
    zwlr_layer_surface_v1_set_anchor(f->layer_surface,
        ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM |
        ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT);
    zwlr_layer_surface_v1_set_exclusive_zone(f->layer_surface, -1);
    zwlr_layer_surface_v1_set_keyboard_interactivity(f->layer_surface, 0);
    zwlr_layer_surface_v1_set_size(f->layer_surface, 0, 0);
    struct wl_region *empty = wl_compositor_create_region(f->compositor);
    wl_surface_set_input_region(f->surface, empty);
    wl_region_destroy(empty);
    wl_surface_commit(f->surface);
    wl_display_flush(f->display);
    return f;
}

void bw_set_state(void *handle, unsigned int bg, unsigned int bg_dim, unsigned int surface,
                  unsigned int accent, unsigned int accent_text,
                  float energy, float pulse, float seed) {
    InkField *f = handle;
    if (!f) return;
    unpack_color(bg, f->tgt_bg);
    unpack_color(bg_dim, f->tgt_bg_dim);
    calm_surface(f->tgt_bg, surface, f->tgt_surface);
    calm_accent(accent, f->tgt_accent);
    calm_accent(accent_text, f->tgt_accent_text);
    if (!isfinite(energy)) energy = 0.3f;
    if (!isfinite(pulse)) pulse = 0.3f;
    if (!isfinite(seed)) seed = 17.0f;
    if (energy < 0.0f) energy = 0.0f;
    if (energy > 1.0f) energy = 1.0f;
    if (pulse < 0.0f) pulse = 0.0f;
    if (pulse > 1.0f) pulse = 1.0f;
    f->tgt_energy = energy;
    f->tgt_pulse = pulse;
    if (!f->seed_locked) {
        f->cur_seed = seed;
        f->tgt_seed = seed;
        f->seed_locked = 1;
    }
    f->dirty = 1;
}

void bw_set_frozen(void *handle, int frozen) {
    InkField *f = handle;
    if (!f) return;
    int next = frozen ? 1 : 0;
    if (f->frozen == next) return;
    f->frozen = next;
    f->dirty = 1;
    if (!next) {
        f->last_us = 0;
        f->next_frame_us = 0;
    }
}

void bw_pulse(void *handle, float strength) {
    InkField *f = handle;
    if (!f || f->frozen) return;
    if (!isfinite(strength)) strength = 0.5f;
    if (strength < 0.0f) strength = 0.0f;
    if (strength > 1.0f) strength = 1.0f;
    f->ripple_radius = 0.04f;
    uint64_t x = f->rng;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    f->rng = x;
    double u1 = (double)((x >> 11) & 0xFFFFFFu) / 16777215.0;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    f->rng = x;
    double u2 = (double)((x >> 11) & 0xFFFFFFu) / 16777215.0;
    f->ripple_rx = (float)(0.14 + 0.72 * u1);
    f->ripple_ry = (float)(0.14 + 0.72 * u2);
    if (strength > f->ripple_alpha) f->ripple_alpha = strength;
}

int bw_pump(void *handle) {
    InkField *f = handle;
    if (!f || f->closed) return 0;
    int64_t now = now_us();
    if (f->frozen) {
        wayland_pump(f, 100);
        if (f->closed) return 0;
        if (f->configured && f->egl_surface == EGL_NO_SURFACE) {
            if (!init_egl(f)) { f->closed = 1; return 0; }
            f->dirty = 1;
        }
        if (f->dirty && f->egl_surface != EGL_NO_SURFACE) render_frame(f);
        return f->closed ? 0 : 1;
    }
    if (f->next_frame_us == 0) f->next_frame_us = now;
    int timeout_ms = 16;
    if (now < f->next_frame_us) {
        int64_t rem = f->next_frame_us - now;
        timeout_ms = (int)((rem + 999) / 1000);
        if (timeout_ms < 0) timeout_ms = 0;
        if (timeout_ms > 50) timeout_ms = 50;
    } else {
        timeout_ms = 0;
    }
    wayland_pump(f, timeout_ms);
    if (f->closed) return 0;
    if (f->configured && f->egl_surface == EGL_NO_SURFACE) {
        if (!init_egl(f)) {
            f->closed = 1;
            return 0;
        }
        int64_t t = now_us();
        f->next_frame_us = t;
    }
    now = now_us();
    if (f->egl_surface != EGL_NO_SURFACE && now >= f->next_frame_us) {
        render_frame(f);
        if (now - f->next_frame_us > 1000000) {
            f->next_frame_us = now + FRAME_US;
        } else {
            f->next_frame_us += FRAME_US;
        }
    }
    return f->closed ? 0 : 1;
}

void bw_destroy(void *handle) {
    InkField *f = handle;
    if (!f) return;
    if (f->egl_display != EGL_NO_DISPLAY) {
        eglMakeCurrent(f->egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (f->egl_context != EGL_NO_CONTEXT) eglDestroyContext(f->egl_display, f->egl_context);
        if (f->egl_surface != EGL_NO_SURFACE) eglDestroySurface(f->egl_display, f->egl_surface);
        if (f->egl_window) wl_egl_window_destroy(f->egl_window);
        eglTerminate(f->egl_display);
    }
    if (f->layer_surface) zwlr_layer_surface_v1_destroy(f->layer_surface);
    if (f->surface) wl_surface_destroy(f->surface);
    if (f->layer_shell) zwlr_layer_shell_v1_destroy(f->layer_shell);
    if (f->compositor) wl_compositor_destroy(f->compositor);
    if (f->registry) wl_registry_destroy(f->registry);
    if (f->display) wl_display_disconnect(f->display);
    free(f);
}
