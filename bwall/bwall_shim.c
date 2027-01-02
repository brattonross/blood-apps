#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <epoxy/egl.h>
#include <epoxy/gl.h>
#include <pulse/error.h>
#include <pulse/pulseaudio.h>
#include <pulse/simple.h>
#include <errno.h>
#include <math.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wlr-layer-shell-unstable-v1-client-protocol.h"

#define PULSE_SLOTS 4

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
    struct wl_callback *frame_cb;
    int frame_ready;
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
    GLint u_flow_time;
    GLint u_energy;
    GLint u_pulse;
    GLint u_seed;
    GLint u_audio_level;
    GLint u_audio_low;
    GLint u_audio_high;
    GLint u_perimeter;
    GLint u_tempo;
    GLint u_heat;
    GLint u_horizon;
    GLint u_pressure;
    GLint u_idle;
    GLint u_media_active;
    GLint u_media_color;
    GLint u_workspace;
    GLint u_weather_a;
    GLint u_weather_b;
    GLint u_weather_blend;
    GLint u_deep;
    GLint u_mid;
    GLint u_light;
    GLint u_sun;
    GLint u_horizon_col;
    GLint u_horizon_y;
    GLint u_sun_pos;
    GLint u_bokeh_amt;
    GLint u_vein;
    GLint u_sun_str;
    GLint u_under;
    GLint u_day_warm;
    GLint u_day_cool;
    GLint u_day_bright;
    GLint u_pulse_pos;
    GLint u_pulse_age;
    GLint u_pulse_str;
    GLint u_dungeon;
    GLint u_dungeon_tex;
    GLint u_dungeon_size;
    GLuint dungeon_tex;
    int has_dungeon_tex;
    int dungeon_w;
    int dungeon_h;
    float cur_dungeon;
    float cur_cold;
    float tgt_cold;
    float cur_warm;
    float tgt_warm;
    float cur_listen;
    float tgt_listen;
    float cur_bloodmoon;
    float tgt_bloodmoon;
    float cur_fx;
    float tgt_fx;
    float cur_lowbatt;
    float tgt_lowbatt;
    float cur_win[4];
    float tgt_win[4];
    float cur_win_on;
    float tgt_win_on;
    float cur_sleep;
    float tgt_sleep;
    float wake_t;
    GLint u_blit_res;
    GLint u_blit_dungeon;
    GLint u_blit_dungeon_tex;
    GLint u_blit_dungeon_size;
    GLint u_blit_energy;
    GLint u_blit_audio_low;
    GLint u_blit_tempo;
    GLint u_blit_heat;
    GLint u_blit_pressure;
    GLint u_blit_idle;
    GLint u_blit_perimeter;
    GLint u_blit_pulse_pos;
    GLint u_blit_pulse_age;
    GLint u_blit_pulse_str;
    GLint u_blit_cold;
    GLint u_blit_warm;
    GLint u_blit_listen;
    GLint u_blit_bloodmoon;
    GLint u_blit_fx;
    GLint u_blit_lowbatt;
    GLint u_blit_win_rect;
    GLint u_blit_win_on;
    GLint u_blit_sleep;
    GLint u_blit_wake;
    GLint u_tex;
    GLint u_blit_time;
    float pulse_x[PULSE_SLOTS];
    float pulse_y[PULSE_SLOTS];
    float pulse_age[PULSE_SLOTS];
    float pulse_str[PULSE_SLOTS];
    int pulse_next;
    uint64_t rng;
    int frozen;
    int suspended;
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
    int tgt_look;
    float cur_deep[3];
    float cur_mid[3];
    float cur_light[3];
    float cur_sun[3];
    float cur_hor[3];
    float cur_hor_y;
    float cur_sun_x;
    float cur_sun_y;
    float cur_bokeh;
    float cur_vein;
    float cur_sun_str;
    float cur_under;
    float slow_audio_level;
    float slow_audio_low;
    float slow_audio_high;
    float cur_energy;
    float cur_pulse;
    float tgt_energy;
    float tgt_pulse;
    float cur_perimeter;
    float tgt_perimeter;
    float cur_tempo;
    float tgt_tempo;
    float cur_heat;
    float tgt_heat;
    float cur_horizon;
    float tgt_horizon;
    float cur_pressure;
    float tgt_pressure;
    float cur_idle;
    float tgt_idle;
    float cur_media_active;
    float tgt_media_active;
    float cur_media_color[3];
    float tgt_media_color[3];
    float cur_workspace;
    float tgt_workspace;
    int weather_a;
    int weather_b;
    float weather_blend;
    float flow_phase;
    float cur_seed;
    float tgt_seed;
    float cur_day_warm;
    float cur_day_cool;
    float cur_day_bright;
    float tgt_day_warm;
    float tgt_day_cool;
    float tgt_day_bright;
    int seed_locked;
    double time_s;
    int64_t last_us;
    pthread_t audio_thread;
    int audio_thread_started;
    int audio_stop;
    int audio_lock_ready;
    pthread_mutex_t audio_lock;
    float audio_level;
    float audio_low;
    float audio_high;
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
    "uniform float u_flow_time;\n"
    "uniform float u_energy;\n"
    "uniform float u_pulse;\n"
    "uniform float u_seed;\n"
    "uniform float u_audio_level;\n"
    "uniform float u_audio_low;\n"
    "uniform float u_audio_high;\n"
    "uniform float u_perimeter;\n"
    "uniform float u_tempo;\n"
    "uniform float u_heat;\n"
    "uniform float u_horizon;\n"
    "uniform float u_pressure;\n"
    "uniform float u_idle;\n"
    "uniform float u_media_active;\n"
    "uniform vec3 u_media_color;\n"
    "uniform float u_workspace;\n"
    "uniform float u_weather_a;\n"
    "uniform float u_weather_b;\n"
    "uniform float u_weather_blend;\n"
    "uniform vec3 u_deep;\n"
    "uniform vec3 u_mid;\n"
    "uniform vec3 u_light;\n"
    "uniform vec3 u_sun;\n"
    "uniform vec3 u_horizon_col;\n"
    "uniform float u_horizon_y;\n"
    "uniform vec2 u_sun_pos;\n"
    "uniform float u_bokeh_amt;\n"
    "uniform float u_vein;\n"
    "uniform float u_sun_str;\n"
    "uniform float u_under;\n"
    "uniform float u_day_warm;\n"
    "uniform float u_day_cool;\n"
    "uniform float u_day_bright;\n"
    "uniform vec2 u_pulse_pos[4];\n"
    "uniform float u_pulse_age[4];\n"
    "uniform float u_pulse_str[4];\n"
    "\n"
    "float hash21(vec2 p) {\n"
    "  p = fract(p * vec2(123.34, 456.21));\n"
    "  p += dot(p, p + 45.32);\n"
    "  return fract(p.x * p.y);\n"
    "}\n"
    "float hash11(float n) { return fract(sin(n * 127.1 + 311.7) * 43758.5453); }\n"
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
    "vec3 hue_shift(vec3 c, float a) {\n"
    "  const vec3 k = vec3(0.57735027);\n"
    "  float ca = cos(a);\n"
    "  float sa = sin(a);\n"
    "  return c * ca + cross(k, c) * sa + k * dot(k, c) * (1.0 - ca);\n"
    "}\n"
    "float hexd(vec2 v) {\n"
    "  v = abs(v);\n"
    "  return max(v.x * 0.8660254 + v.y * 0.5, v.y);\n"
    "}\n"
    "vec3 weather_snow(vec2 uv, float aspect, float t, float density, float heavy, vec3 pale, vec3 cool) {\n"
    "  vec3 col = vec3(0.0);\n"
    "  float drift = 0.0018 * t + 0.028 * sin(t * 0.11 + 0.7) + 0.011 * sin(t * 0.27 + 2.1);\n"
    "  for (int i = 0; i < 96; i++) {\n"
    "    float fi = float(i);\n"
    "    float h1 = hash21(vec2(fi * 1.73 + 3.1, 0.71));\n"
    "    float h2 = hash21(vec2(fi * 2.91 + 7.3, 5.17));\n"
    "    float h3 = hash21(vec2(fi * 4.13 + 1.9, 9.31));\n"
    "    float h4 = fract(h1 * 13.37 + h2 * 7.91);\n"
    "    float h5 = fract(h2 * 5.73 + h3 * 11.17);\n"
    "    float h6 = fract(h3 * 8.41 + h1 * 4.67);\n"
    "    if (h6 > density) continue;\n"
    "    float z = pow(h3, 0.72);\n"
    "    float speed = mix(0.086, 0.022, z) * (0.78 + 0.44 * h4) * (1.0 + 0.25 * heavy);\n"
    "    float sway_amp = mix(0.014, 0.0020, z) * (0.60 + 0.80 * h5);\n"
    "    float sway_freq = mix(0.55, 1.35, h1);\n"
    "    float sway = sin(t * sway_freq + h2 * 6.2831853) + 0.25 * sin(t * sway_freq * 2.3 + h4 * 6.2831853);\n"
    "    float x = h1 + drift * mix(1.0, 0.42, z) + sway * sway_amp;\n"
    "    x = fract(x);\n"
    "    float y = fract(h2 - t * speed);\n"
    "    float fade = smoothstep(0.0, 0.025, y) * (1.0 - smoothstep(0.975, 1.0, y));\n"
    "    fade *= smoothstep(0.0, 0.015, x) * (1.0 - smoothstep(0.985, 1.0, x));\n"
    "    vec2 dv = vec2((uv.x - x) * aspect, uv.y - y);\n"
    "    float d2 = dot(dv, dv);\n"
    "    float size = mix(0.0165, 0.0032, pow(z, 0.78)) * (0.72 + 0.56 * h4) * (1.0 + 0.12 * heavy);\n"
    "    float s2 = size * size;\n"
    "    float soft = mix(0.68, 0.46, z);\n"
    "    float inner = 1.0 - soft;\n"
    "    float disc = 1.0 - smoothstep(s2 * inner * inner, s2, d2);\n"
    "    float hf = max(0.0, 1.0 - d2 / (s2 * 12.0));\n"
    "    float halo = hf * hf * hf * mix(0.28, 0.07, z);\n"
    "    float twinkle = 1.0 + mix(0.05, 0.12, z) * sin(t * mix(0.6, 1.8, h5) + h3 * 6.2831853);\n"
    "    float lum = mix(0.140, 0.165, smoothstep(0.0, 1.0, z)) * (0.72 + 0.56 * h4);\n"
    "    vec3 tint = mix(mix(pale, vec3(0.970, 0.985, 1.0), 0.55), cool, 0.14 * z);\n"
    "    col += tint * (disc + halo) * lum * twinkle * fade;\n"
    "  }\n"
    "  return col;\n"
    "}\n"
    "vec3 weather_layer(vec2 uv, float kind, float t) {\n"
    "  if (kind < 1.5) return vec3(0.0);\n"
    "  float aspect = u_res.x / max(u_res.y, 1.0);\n"
    "  vec2 q = vec2(uv.x * aspect, uv.y);\n"
    "  float band = smoothstep(0.0, 0.18, uv.y) * (1.0 - smoothstep(0.60, 0.95, uv.y));\n"
    "  float low = 1.0 - smoothstep(0.05, 0.55, uv.y);\n"
    "  vec3 col = vec3(0.0);\n"
    "  vec3 cool = mix(vec3(0.62, 0.70, 0.78), u_light, 0.35);\n"
    "  vec3 pale = mix(u_light, vec3(1.0), 0.30);\n"
    "  if (kind < 2.5) {\n"
    "    float cl = fbm(vec2(q.x * 1.2 + t * 0.006, q.y * 3.4 + sin(q.x * 1.1) * 0.25 + t * 0.004));\n"
    "    col += cool * smoothstep(0.45, 0.80, cl) * band * 0.045;\n"
    "    col += cool * low * 0.012;\n"
    "  } else if (kind < 3.5) {\n"
    "    float cl = fbm(vec2(q.x * 1.4 + t * 0.008, q.y * 3.0 + t * 0.005));\n"
    "    float cl2 = fbm(vec2(q.x * 2.6 - t * 0.006, q.y * 4.2 + 3.2));\n"
    "    float m = (0.55 + 0.45 * smoothstep(0.35, 0.75, cl)) * (0.65 + 0.35 * cl2);\n"
    "    col += cool * m * band * 0.075;\n"
    "    col += cool * low * 0.028;\n"
    "  } else if (kind < 4.5) {\n"
    "    float wisp = fbm(vec2(q.x * 1.3 + t * 0.008, q.y * 5.5 + sin(q.x * 1.6 + t * 0.02) * 0.5));\n"
    "    col += pale * smoothstep(0.32, 0.82, wisp) * band * 0.070;\n"
    "    col += cool * low * 0.022;\n"
    "  } else if (kind < 7.5) {\n"
    "    float dens = kind < 5.5 ? 0.050 : (kind < 6.5 ? 0.080 : 0.110);\n"
    "    float veil = fbm(vec2(q.x * 7.0 + 1.7, q.y * 0.9 + t * 0.55));\n"
    "    float veil2 = fbm(vec2(q.x * 13.0 + 4.3, q.y * 1.6 + t * 0.90));\n"
    "    col += cool * (smoothstep(0.36, 0.78, veil) * 0.65 + smoothstep(0.42, 0.80, veil2) * 0.35) * band * dens;\n"
    "    col += cool * low * 0.020;\n"
    "  } else if (kind < 9.5) {\n"
    "    float heavy = kind < 8.5 ? 0.0 : 1.0;\n"
    "    float dens = kind < 8.5 ? 0.78 : 0.99;\n"
    "    col += weather_snow(uv, aspect, t, dens, heavy, pale, cool) * (0.82 + 0.22 * band);\n"
    "    col += pale * low * 0.020;\n"
    "  } else {\n"
    "    float veil = fbm(vec2(q.x * 6.0 + 2.1, q.y * 0.8 + t * 0.7));\n"
    "    float veil2 = fbm(vec2(q.x * 11.0 + 0.4, q.y * 1.4 + t * 1.1));\n"
    "    col += cool * (smoothstep(0.32, 0.78, veil) * 0.7 + smoothstep(0.40, 0.80, veil2) * 0.4) * band * 0.14;\n"
    "    col += mix(cool, u_horizon_col, 0.4) * low * 0.05;\n"
    "    float glow = 0.5 + 0.5 * sin(t * 0.17 + 0.4);\n"
    "    col += cool * glow * 0.015 * band;\n"
    "  }\n"
    "  return col;\n"
    "}\n"
    "vec3 bokeh_layer(vec2 uv, float aspect, float t) {\n"
    "  vec2 q = vec2(uv.x * aspect, uv.y);\n"
    "  vec3 col = vec3(0.0);\n"
    "  float amt = clamp(u_bokeh_amt, 0.0, 1.0);\n"
    "  for (int i = 0; i < 14; i++) {\n"
    "    float fi = float(i);\n"
    "    float h1 = hash11(fi * 17.31 + u_seed * 0.37 + 3.1);\n"
    "    float h2 = hash11(fi * 7.77 + u_seed * 0.11 + 11.3);\n"
    "    float h3 = hash11(fi * 3.13 + 5.9 + u_seed * 0.05);\n"
    "    float h4 = hash11(fi * 5.71 + 9.2 + u_seed * 0.02);\n"
    "    if (h4 > 0.10 + 0.90 * amt) continue;\n"
    "    float speed = mix(0.0025, 0.0090, h2);\n"
    "    float y = fract(h3 + t * speed);\n"
    "    float fade = smoothstep(0.0, 0.07, y) * (1.0 - smoothstep(0.93, 1.0, y));\n"
    "    float x = 0.08 + 0.84 * h1 + 0.018 * sin(t * 0.07 + fi * 2.3);\n"
    "    float rb = 1.0 + 0.06 * sin(t * 0.11 + fi * 1.7);\n"
    "    float radius = mix(0.030, 0.115, h2 * h2) * rb * (1.0 + 0.20 * u_audio_high);\n"
    "    vec2 c = vec2(x * aspect, y);\n"
    "    vec2 dv = q - c;\n"
    "    float d = (i == 3 || i == 9) ? hexd(dv) : length(dv);\n"
    "    float disc = 1.0 - smoothstep(radius * 0.62, radius, d);\n"
    "    float lum = mix(0.05, 0.12, h3) * (0.80 + 0.35 * u_audio_high + 0.15 * u_pulse) * fade;\n"
    "    vec3 tint = mix(u_light, u_sun, 0.35 + 0.45 * h2);\n"
    "    tint = mix(tint, u_media_color, 0.30 * u_media_active);\n"
    "    col += tint * disc * lum;\n"
    "  }\n"
    "  return col;\n"
    "}\n"
    "void main() {\n"
    "  vec2 uv = v_uv;\n"
    "  float aspect = u_res.x / max(u_res.y, 1.0);\n"
    "  vec2 p = (uv - 0.5) * vec2(aspect, 1.0) * 2.0;\n"
    "  float t = u_flow_time + u_seed * 0.001;\n"
    "  float ang = (u_workspace - 0.5) * 1.10;\n"
    "  float ca = cos(ang);\n"
    "  float sa = sin(ang);\n"
    "  vec2 s = mat2(ca, -sa, sa, ca) * p * 0.62 + vec2(u_seed * 0.013 + u_workspace * 0.08, u_seed * 0.023 - 0.06 * t);\n"
    "  float f = fbm(s + vec2(0.05 * sin(t * 0.5 + 0.8), 0.04 * cos(t * 0.4)));\n"
    "  float g = fbm(s * 1.18 + vec2(3.7, 1.9) - vec2(0.0, 0.05 * t));\n"
    "  float h = fbm(s * 1.42 + 1.2 * vec2(f - 0.5, g - 0.5) + vec2(7.3, 2.1) + vec2(0.03 * t, 0.0));\n"
    "  float wash = smoothstep(0.22, 0.86, f);\n"
    "  float hy = clamp(u_horizon_y, 0.06, 0.94);\n"
    "  float v = uv.y;\n"
    "  vec3 lowc = mix(u_deep, u_mid, 0.30);\n"
    "  lowc = mix(lowc, u_horizon_col, u_under * 0.55);\n"
    "  vec3 horc = mix(u_mid, u_light, 0.32);\n"
    "  vec3 topc = mix(u_deep, u_mid, 0.12);\n"
    "  vec3 col = mix(lowc, horc, smoothstep(0.0, hy, v));\n"
    "  col = mix(col, topc, smoothstep(hy, 1.0, v));\n"
    "  col = mix(col, mix(u_mid, u_light, 0.45), wash * (0.34 + 0.10 * u_energy));\n"
    "  col = mix(col, u_deep, smoothstep(0.50, 0.95, g) * 0.22);\n"
    "  col += mix(u_mid, u_light, 0.60) * smoothstep(0.55, 0.95, h) * 0.045 * (0.70 + 0.50 * u_energy);\n"
    "  float hd = v - hy;\n"
    "  float hband = exp(-hd * hd * 34.0);\n"
    "  float hsoft = exp(-hd * hd * 6.5);\n"
    "  float below = 1.0 - smoothstep(-0.06, 0.0, hd);\n"
    "  float hsheen = exp(-max(-hd, 0.0) * 7.0) * below;\n"
    "  col = mix(col, u_horizon_col, hband * (0.30 + 0.12 * u_horizon + 0.08 * u_audio_low));\n"
    "  col += u_horizon_col * hsoft * 0.10;\n"
    "  col += mix(u_horizon_col, u_light, 0.5) * hsheen * 0.07;\n"
    "  vec2 sun_uv = u_sun_pos + vec2(0.010 * sin(u_time * 0.09 + 0.4), 0.007 * sin(u_time * 0.07 + 1.3));\n"
    "  vec2 sd = (uv - sun_uv) * vec2(aspect, 1.0);\n"
    "  float d2 = dot(sd, sd);\n"
    "  float core = exp(-d2 * 46.0);\n"
    "  float halo = exp(-d2 * 7.5);\n"
    "  float halo2 = exp(-d2 * 1.8);\n"
    "  float breathe = 0.86 + 0.14 * sin(u_time * 0.14 + 0.6);\n"
    "  float sun_amt = (0.22 + 0.95 * u_sun_str) * breathe * (1.0 + 0.45 * u_audio_low + 0.18 * u_energy + 0.22 * u_horizon);\n"
    "  col += u_sun * (core * 0.50 + halo * 0.20 + halo2 * 0.09) * sun_amt;\n"
    "  float streak = exp(-pow(sd.y * 30.0, 2.0)) * exp(-pow(sd.x * 1.7, 2.0));\n"
    "  col += u_sun * streak * 0.07 * sun_amt;\n"
    "  col += u_media_color * halo2 * 0.06 * u_media_active * breathe;\n"
    "  if (u_vein > 0.01) {\n"
    "    for (int k = 0; k < 3; k++) {\n"
    "      float fk = float(k);\n"
    "      float x0 = 0.26 + 0.17 * fk;\n"
    "      float xs = 0.13 * sin(uv.y * 6.4 + fk * 2.3 + t * 0.15) + 0.05 * sin(uv.y * 14.0 + fk * 1.7);\n"
    "      float d = abs(uv.x - (x0 + xs));\n"
    "      float vein = exp(-d * d * 9000.0) * smoothstep(0.15, 0.25, uv.y) * (1.0 - smoothstep(0.85, 0.95, uv.y));\n"
    "      col += mix(u_light, vec3(1.0), 0.5) * vein * 0.085 * u_vein;\n"
    "    }\n"
    "  }\n"
    "  col += bokeh_layer(uv, aspect, u_time);\n"
    "  vec3 pulse_col = mix(u_light, u_sun, 0.5);\n"
    "  vec2 q = vec2(uv.x * aspect, uv.y);\n"
    "  for (int i = 0; i < 4; i++) {\n"
    "    float age = u_pulse_age[i];\n"
    "    if (age < 0.0 || age > 16.0) continue;\n"
    "    float str = u_pulse_str[i];\n"
    "    vec2 c = vec2(u_pulse_pos[i].x * aspect, u_pulse_pos[i].y + age * 0.005);\n"
    "    float r = 0.040 + 0.007 * min(age, 10.0);\n"
    "    vec2 dv = q - c;\n"
    "    float dl = length(dv);\n"
    "    float disc = 1.0 - smoothstep(r * 0.55, r, dl);\n"
    "    float fade = smoothstep(0.0, 0.7, age) * (1.0 - smoothstep(2.2, 15.0, age));\n"
    "    col += pulse_col * disc * fade * (0.07 + 0.10 * str);\n"
    "    float breath = exp(-dot(dv, dv) * 13.0) * smoothstep(0.0, 0.5, age) * exp(-age * 0.42);\n"
    "    col += pulse_col * breath * (0.05 + 0.09 * str);\n"
    "  }\n"
    "  vec3 wx;\n"
    "  if (u_weather_blend >= 0.999 || abs(u_weather_a - u_weather_b) < 0.001) {\n"
    "    wx = weather_layer(uv, u_weather_b, u_time);\n"
    "  } else {\n"
    "    vec3 wx_a = weather_layer(uv, u_weather_a, u_time);\n"
    "    vec3 wx_b = weather_layer(uv, u_weather_b, u_time);\n"
    "    wx = mix(wx_a, wx_b, u_weather_blend);\n"
    "  }\n"
    "  col += wx;\n"
    "  float vig = 1.0 - smoothstep(0.35, 1.55, length((uv - 0.5) * vec2(1.0, 1.35)));\n"
    "  col *= mix(0.88, 1.0, vig);\n"
    "  vec2 ep = min(uv, vec2(1.0) - uv) * vec2(aspect, 1.0);\n"
    "  float edge = exp(-min(ep.x, ep.y) * 7.0);\n"
    "  float pb = 0.80 + 0.20 * sin(u_time * 0.33);\n"
    "  col += mix(u_light, u_horizon_col, 0.45) * edge * u_perimeter * (0.14 * pb);\n"
    "  col *= mix(1.0, 0.80, u_idle);\n"
    "  float heat_y = exp(-pow((uv.y - 0.32) * 2.2, 2.0));\n"
    "  float heat_n = fbm(vec2(uv.x * 1.8, uv.y * 1.6) + vec2(0.0, u_time * 0.02));\n"
    "  col += vec3(1.0, 0.66, 0.38) * heat_y * (0.45 + 0.55 * heat_n) * u_heat * 0.075;\n"
    "  col += u_sun * hsoft * u_horizon * 0.09;\n"
    "  vec3 ws_tint = clamp(hue_shift(u_sun, (u_workspace - 0.5) * 1.10), 0.0, 1.0);\n"
    "  float ws_amt = 0.10 + 0.05 * u_energy;\n"
    "  col = mix(col, col * (0.86 + 0.28 * ws_tint), ws_amt);\n"
    "  col += ws_tint * 0.010 * ws_amt;\n"
    "  float tension = 0.5 + 0.5 * sin(u_time * 0.08 + uv.y * 4.0);\n"
    "  col = mix(col, col * vec3(1.04, 0.96, 0.90), u_pressure * 0.30);\n"
    "  col += vec3(0.95, 0.45, 0.24) * tension * u_pressure * 0.010;\n"
    "  col *= 0.965 + 0.035 * sin(u_time * 0.09 + u_seed * 0.01);\n"
    "  float lum = dot(col, vec3(0.299, 0.587, 0.114));\n"
    "  col = mix(vec3(lum), col, 0.88);\n"
    "  col *= mix(vec3(1.0), vec3(1.07, 1.01, 0.92), u_day_warm * 0.55);\n"
    "  col *= mix(vec3(1.0), vec3(0.94, 0.98, 1.05), u_day_cool * 0.50);\n"
    "  col *= 1.0 + 0.035 * u_day_bright;\n"
    "  col = col * 0.94 + vec3(0.026, 0.024, 0.030);\n"
    "  frag = vec4(max(col, vec3(0.0)), 1.0);\n"
    "}\n";

static const char *FS_BLIT =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 v_uv;\n"
    "out vec4 frag;\n"
    "uniform sampler2D u_tex;\n"
    "uniform float u_time;\n"
    "uniform vec2 u_res;\n"
    "uniform float u_dungeon;\n"
    "uniform sampler2D u_dungeon_tex;\n"
    "uniform vec2 u_dungeon_size;\n"
    "uniform float u_energy;\n"
    "uniform float u_audio_low;\n"
    "uniform float u_tempo;\n"
    "uniform float u_heat;\n"
    "uniform float u_pressure;\n"
    "uniform float u_idle;\n"
    "uniform float u_perimeter;\n"
    "uniform float u_cold;\n"
    "uniform float u_warm;\n"
    "uniform float u_listen;\n"
    "uniform float u_bloodmoon;\n"
    "uniform float u_fx;\n"
    "uniform float u_lowbatt;\n"
    "uniform vec4 u_win_rect;\n"
    "uniform float u_win_on;\n"
    "uniform float u_sleep;\n"
    "uniform float u_wake;\n"
    "uniform vec2 u_pulse_pos[4];\n"
    "uniform float u_pulse_age[4];\n"
    "uniform float u_pulse_str[4];\n"
    "\n"
    "float hash21(vec2 p) {\n"
    "  vec3 p3 = fract(vec3(p.xyx) * 0.1031);\n"
    "  p3 += dot(p3, p3.yzx + 33.33);\n"
    "  return fract((p3.x + p3.y) * p3.z);\n"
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
    "vec3 dungeon_layer(vec2 uv, float aspect, float t) {\n"
    "  vec2 duv = uv - 0.5;\n"
    "  duv.y = -duv.y;\n"
    "  float ra = u_res.x / max(u_res.y, 1.0);\n"
    "  float ta = u_dungeon_size.x / max(u_dungeon_size.y, 1.0);\n"
    "  if (ra > ta) duv.y *= ta / ra; else duv.x *= ra / ta;\n"
    "  duv += 0.5;\n"
    "  vec3 col = texture(u_dungeon_tex, clamp(duv, 0.001, 0.999)).rgb;\n"
    "  float fx = clamp(u_fx, 0.0, 1.6);\n"
    "  float breathe = 1.0 + (0.020 * sin(t * 0.31) + 0.012 * sin(t * 0.83 + 1.7)) * mix(0.35, 1.0, fx);\n"
    "  float warmMask = clamp((col.r - col.b) * 3.0, 0.0, 1.0) * smoothstep(0.06, 0.42, col.r);\n"
    "  vec2 cell = floor(uv * vec2(18.0, 11.0));\n"
    "  float cellSeed = hash21(cell + 3.7);\n"
    "  float slowFl = 0.5 + 0.5 * sin(t * (2.2 + 2.4 * cellSeed) + sin(t * 0.63 + cellSeed * 5.0) * 1.3);\n"
    "  float fastFl = 0.5 + 0.5 * sin(t * (6.5 + 5.0 * cellSeed) + cellSeed * 17.0);\n"
    "  float flick = mix(slowFl, fastFl, 0.32 + 0.15 * cellSeed);\n"
    "  float warmDrive = (0.070 + 0.070 * u_warm + 0.050 * u_listen + 0.045 * u_audio_low + 0.030 * u_energy) * (1.0 - 0.45 * u_cold);\n"
    "  col *= breathe;\n"
    "  col *= 1.0 + warmMask * flick * warmDrive * fx;\n"
    "  col += mix(vec3(1.0, 0.30, 0.06), vec3(1.0, 0.60, 0.22), cellSeed) * warmMask * flick * (0.020 + 0.030 * u_warm + 0.020 * u_listen) * fx;\n"
    "  col = mix(col, col * vec3(0.78, 0.90, 1.12), u_cold * 0.55);\n"
    "  float lum = dot(col, vec3(0.299, 0.587, 0.114));\n"
    "  col *= mix(1.0, 0.78 + 0.22 * smoothstep(0.02, 0.45, lum), u_cold * 0.70);\n"
    "  col = mix(col, col * vec3(1.12, 0.95, 0.80), u_warm * 0.30);\n"
    "  col = mix(col, col * vec3(1.08, 0.96, 0.88), u_listen * 0.18);\n"
    "  vec2 q = vec2(uv.x * aspect, uv.y);\n"
    "  float fog = fbm(vec2(q.x * 0.9 + t * 0.007, q.y * 2.4 - t * 0.006));\n"
    "  float fog2 = fbm(vec2(q.x * 2.1 - t * 0.010, q.y * 3.8 + 2.7));\n"
    "  vec3 fogCol = mix(vec3(0.24, 0.36, 0.56), vec3(0.44, 0.26, 0.24), u_warm * 0.45 + u_bloodmoon * 0.35);\n"
    "  col += fogCol * smoothstep(0.34, 0.86, fog) * (0.030 + 0.024 * fog2) * (1.0 + 0.35 * u_cold);\n"
    "  float lowmist = fbm(vec2(q.x * 1.6 + t * 0.012, q.y * 5.2 - t * 0.015));\n"
    "  float mistH = mix(0.48, 0.62, u_idle);\n"
    "  float mistAmt = 0.045 + 0.075 * u_idle + 0.020 * u_cold;\n"
    "  col += mix(vec3(0.20, 0.27, 0.36), vec3(0.34, 0.14, 0.16), u_bloodmoon * 0.4) * smoothstep(0.32, 0.88, lowmist) * (1.0 - smoothstep(0.08, mistH, uv.y)) * mistAmt;\n"
    "  vec2 pc = vec2(0.467 * aspect, 0.612);\n"
    "  float pd = length(q - pc);\n"
    "  float portal = exp(-pd * pd * 26.0);\n"
    "  float slow = 0.5 + 0.5 * sin(t * 1.1);\n"
    "  float pulse_r = slow * (0.5 + 0.5 * sin(t * 0.37 + 0.8));\n"
    "  float portalDrive = 0.030 + 0.028 * pulse_r + 0.04 * u_audio_low + 0.025 * u_energy + 0.05 * u_warm + 0.06 * u_bloodmoon;\n"
    "  col += vec3(0.95, 0.10, 0.03) * portal * portalDrive * fx;\n"
    "  for (int i = 0; i < 54; i++) {\n"
    "    float fi = float(i);\n"
    "    float h1 = hash21(vec2(fi * 1.37 + 3.1, 0.71));\n"
    "    float h2 = hash21(vec2(fi * 2.91 + 7.3, 5.17));\n"
    "    float h3 = hash21(vec2(fi * 4.13 + 1.9, 9.31));\n"
    "    float h4 = fract(h1 * 13.37 + h2 * 7.91);\n"
    "    float speed = 0.008 + 0.024 * h3;\n"
    "    float y = fract(h2 + t * speed * (0.65 + 0.35 * u_tempo));\n"
    "    float x = h1 + 0.014 * sin(t * (0.35 + h4 * 0.8) + h2 * 6.2831853);\n"
    "    float fade = smoothstep(0.0, 0.05, y) * (1.0 - smoothstep(0.60, 0.95, y));\n"
    "    vec2 dv = vec2((uv.x - x) * aspect, uv.y - y);\n"
    "    float d2 = dot(dv, dv);\n"
    "    float size = 0.0013 + 0.0028 * h4;\n"
    "    float s2 = size * size;\n"
    "    float disc = 1.0 - smoothstep(s2 * 0.20, s2, d2);\n"
    "    float halo = exp(-d2 / (s2 * 16.0)) * 0.38;\n"
    "    float tw = 0.50 + 0.50 * sin(t * (1.0 + 2.6 * h3) + h1 * 6.2831853);\n"
    "    float lum = (0.085 + 0.13 * h3) * (0.55 + 0.5 * u_energy + 0.55 * u_audio_low) * fade * tw;\n"
    "    col += mix(vec3(1.0, 0.34, 0.09), vec3(1.0, 0.62, 0.26), h4) * (disc + halo) * lum;\n"
    "  }\n"
    "  for (int i = 0; i < 36; i++) {\n"
    "    float fi = float(i) + 80.0;\n"
    "    float h1 = hash21(vec2(fi * 1.19 + 3.7, 1.31));\n"
    "    float h2 = hash21(vec2(fi * 2.53 + 6.1, 4.77));\n"
    "    float h3 = hash21(vec2(fi * 3.71 + 2.9, 8.13));\n"
    "    float y = fract(h2 - t * (0.006 + 0.010 * h3));\n"
    "    float x = h1 + 0.018 * sin(t * (0.2 + h3 * 0.5) + h2 * 6.2831853) + t * 0.002 * (h3 - 0.5);\n"
    "    x = fract(x);\n"
    "    float fade = smoothstep(0.0, 0.08, y) * (1.0 - smoothstep(0.88, 1.0, y));\n"
    "    vec2 dv = vec2((uv.x - x) * aspect, uv.y - y);\n"
    "    float d2 = dot(dv, dv);\n"
    "    float size = 0.0014 + 0.0022 * h3;\n"
    "    float s2 = size * size;\n"
    "    float disc = 1.0 - smoothstep(s2 * 0.4, s2, d2);\n"
    "    float lum = (0.025 + 0.045 * h3) * fade * (0.7 + 0.5 * u_energy);\n"
    "    col += vec3(0.42, 0.50, 0.58) * disc * lum;\n"
    "  }\n"
    "  for (int i = 0; i < 4; i++) {\n"
    "    float age = u_pulse_age[i];\n"
    "    if (age < 0.0 || age > 16.0) continue;\n"
    "    float str = u_pulse_str[i];\n"
    "    vec2 c = vec2(u_pulse_pos[i].x * aspect, u_pulse_pos[i].y + age * 0.005);\n"
    "    vec2 dv = q - c;\n"
    "    float breath = exp(-dot(dv, dv) * 18.0) * smoothstep(0.0, 0.6, age) * exp(-age * 0.5);\n"
    "    col += mix(vec3(1.0, 0.38, 0.12), vec3(1.0, 0.15, 0.10), 0.35) * breath * (0.035 + 0.080 * str) * mix(0.35, 1.0, fx);\n"
    "    for (int j = 0; j < 14; j++) {\n"
    "      float fj = float(j);\n"
    "      vec2 sd = vec2(float(i) * 7.13 + fj * 3.71 + 1.3, fj * 1.91 + float(i) * 2.7 + 5.2);\n"
    "      float h1 = hash21(sd);\n"
    "      float h2 = hash21(sd + vec2(3.1, 7.7));\n"
    "      float h3 = hash21(sd + vec2(9.2, 1.4));\n"
    "      float life = 2.2 + 3.8 * h3;\n"
    "      if (age < life) {\n"
    "        float a = age / life;\n"
    "        float ang = h1 * 6.2831853;\n"
    "        vec2 e = c + vec2(cos(ang), sin(ang) * 0.75) * (0.015 + 0.075 * a) + vec2(0.0, 0.11 * a * a * (0.4 + h3) + 0.015 * sin(t * 1.7 + h1 * 9.0) * a);\n"
    "        vec2 ed = q - e;\n"
    "        float es = 0.0015 + 0.0018 * h2;\n"
    "        float dotr = 1.0 - smoothstep(es * es * 0.3, es * es, dot(ed, ed));\n"
    "        float halo = exp(-dot(ed, ed) / (es * es * 11.0)) * 0.30;\n"
    "        float fade = smoothstep(0.0, 0.07, a) * (1.0 - smoothstep(0.55, 1.0, a));\n"
    "        float fl = 0.55 + 0.45 * sin(t * (9.0 + 13.0 * h1) + h2 * 22.0);\n"
    "        col += mix(vec3(1.0, 0.26, 0.05), vec3(1.0, 0.64, 0.20), h2) * (dotr + halo) * fade * fl * (0.10 + 0.16 * str) * fx;\n"
    "      }\n"
    "    }\n"
    "  }\n"
    "  vec2 ep = min(uv, vec2(1.0) - uv) * vec2(aspect, 1.0);\n"
    "  float edge = exp(-min(ep.x, ep.y) * 7.5);\n"
    "  float pb = 0.75 + 0.25 * sin(t * 0.33);\n"
    "  col += vec3(0.95, 0.32, 0.10) * edge * u_perimeter * (0.11 * pb);\n"
    "  col += vec3(1.0, 0.42, 0.15) * u_heat * 0.016;\n"
    "  float slowPulse = pow(0.5 + 0.5 * sin(t * 1.09 + sin(t * 0.27)), 2.5);\n"
    "  float crimson = u_pressure * (0.30 + 0.70 * slowPulse) + u_lowbatt * (0.35 + 0.65 * pow(0.5 + 0.5 * sin(t * 2.3), 2.0));\n"
    "  col = mix(col, col * vec3(1.09, 0.86, 0.82), min(1.0, u_pressure * 0.34 + u_lowbatt * 0.22));\n"
    "  col *= mix(1.0, 0.72, u_idle);\n"
    "  float topCorner = smoothstep(0.45, 1.20, length(vec2((uv.x - 0.5) * aspect * 0.62, (uv.y - 1.0) * 1.25)));\n"
    "  col *= 1.0 - topCorner * u_idle * 0.34;\n"
    "  float heart = pow(0.5 + 0.5 * sin(t * 1.17), 6.0);\n"
    "  float edge_glow = exp(-min(ep.x, ep.y) * 5.2);\n"
    "  float heartIdle = u_idle * (0.30 + 0.70 * heart);\n"
    "  col += vec3(0.40, 0.025, 0.035) * edge_glow * (0.016 + 0.070 * heartIdle + 0.105 * crimson) * mix(0.35, 1.0, fx);\n"
    "  col += vec3(0.34, 0.02, 0.025) * smoothstep(0.34, 0.88, lowmist) * (1.0 - smoothstep(0.08, 0.42, uv.y)) * (0.022 + 0.022 * heart + 0.050 * u_idle) * (1.0 + 0.4 * crimson);\n"
    "  if (u_win_on > 0.001) {\n"
    "    vec4 r = u_win_rect;\n"
    "    float bx = smoothstep(r.x - 0.004, r.x + 0.004, uv.x) * (1.0 - smoothstep(r.z - 0.004, r.z + 0.004, uv.x));\n"
    "    float by = smoothstep(r.y - 0.004, r.y + 0.004, uv.y) * (1.0 - smoothstep(r.w - 0.004, r.w + 0.004, uv.y));\n"
    "    float inside = bx * by * u_win_on;\n"
    "    col *= mix(1.0, 0.87, inside);\n"
    "    col = mix(col, col * vec3(0.92, 0.96, 1.06), inside * 0.55);\n"
    "    vec2 wd = max(max(r.xy - uv, uv - r.zw), vec2(0.0));\n"
    "    float edgeD = length(wd);\n"
    "    float rim = exp(-edgeD * 24.0) * (1.0 - inside) * u_win_on;\n"
    "    col += vec3(1.0, 0.42, 0.18) * rim * (0.030 + 0.012 * u_warm) * (0.75 + 0.25 * sin(t * 0.7)) * fx;\n"
    "    float drop = exp(-edgeD * 8.0) * (1.0 - inside) * u_win_on;\n"
    "    col *= 1.0 - 0.10 * drop;\n"
    "  }\n"
    "  if (u_bloodmoon > 0.001) {\n"
    "    col *= mix(vec3(1.0), vec3(0.80, 0.52, 0.58), u_bloodmoon * 0.72);\n"
    "    vec2 mc = vec2(aspect * 0.77, 0.775);\n"
    "    float mr = 0.068;\n"
    "    vec2 md = q - mc;\n"
    "    float md2 = dot(md, md);\n"
    "    float crat = fbm(md * 26.0 + 2.0);\n"
    "    float disc = 1.0 - smoothstep(mr * mr * 0.55, mr * mr * 1.12, md2);\n"
    "    vec3 moonCol = mix(vec3(0.62, 0.09, 0.15), vec3(0.95, 0.34, 0.34), smoothstep(0.25, 0.80, crat));\n"
    "    float halo = exp(-md2 / (mr * mr * 7.0)) * 0.34 + exp(-md2 / (mr * mr * 26.0)) * 0.16;\n"
    "    float moonBreath = 0.86 + 0.14 * sin(t * 0.23);\n"
    "    float cloud = 0.70 + 0.30 * fbm(vec2(q.x * 2.2 + t * 0.005, q.y * 2.8));\n"
    "    col += (moonCol * disc * (0.16 + 0.22 * crat) + moonCol * halo * 0.48) * cloud * u_bloodmoon * moonBreath * mix(0.55, 1.0, fx);\n"
    "  }\n"
    "  col *= mix(1.0, 0.32, u_sleep);\n"
    "  if (u_wake > 0.001) {\n"
    "    col *= 1.0 + 0.10 * u_wake;\n"
    "    col += vec3(0.55, 0.04, 0.06) * exp(-min(ep.x, ep.y) * 4.5) * u_wake * 0.30;\n"
    "  }\n"
    "  float vig = 1.0 - smoothstep(0.38, 1.60, length((uv - 0.5) * vec2(1.0, 1.38)));\n"
    "  col *= mix(mix(0.68, 0.58, u_idle), 1.0, vig);\n"
    "  col *= 0.955;\n"
    "  return max(col, vec3(0.0));\n"
    "}\n"
    "void main() {\n"
    "  vec3 col = texture(u_tex, v_uv).rgb;\n"
    "  float aspect = u_res.x / max(u_res.y, 1.0);\n"
    "  if (u_dungeon > 0.001) {\n"
    "    vec3 dcol = dungeon_layer(v_uv, aspect, u_time);\n"
    "    col = mix(col, dcol, clamp(u_dungeon, 0.0, 1.0));\n"
    "  }\n"
    "  vec2 fp = floor(gl_FragCoord.xy);\n"
    "  float gframe = floor(u_time * 12.0);\n"
    "  float g1 = hash21(fp + vec2(gframe * 13.7, gframe * 5.1));\n"
    "  float g2 = hash21(floor(fp * 0.5) + vec2(gframe * 3.1, gframe * 7.7) + 41.0);\n"
    "  float grain = (g1 - 0.5) * 0.65 + (g2 - 0.5) * 0.45;\n"
    "  col += grain * 0.031;\n"
    "  frag = vec4(max(col, vec3(0.0)), 1.0);\n"
    "}\n"
;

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

typedef struct {
    float deep[3];
    float mid[3];
    float light[3];
    float sun[3];
    float hor[3];
    float hor_y;
    float sun_x;
    float sun_y;
    float bokeh;
    float vein;
    float sun_str;
    float under;
} DreamLook;

static const DreamLook DREAM_LOOKS[7] = {
    { {0.204f, 0.133f, 0.235f}, {0.541f, 0.373f, 0.502f}, {0.941f, 0.792f, 0.749f}, {1.000f, 0.851f, 0.722f}, {0.906f, 0.639f, 0.659f}, 0.36f, 0.42f, 0.40f, 0.85f, 0.0f, 0.45f, 0.35f },
    { {0.302f, 0.345f, 0.463f}, {0.592f, 0.600f, 0.722f}, {0.914f, 0.949f, 0.969f}, {0.969f, 0.945f, 0.973f}, {0.812f, 0.737f, 0.851f}, 0.50f, 0.34f, 0.62f, 1.00f, 0.0f, 0.55f, 0.20f },
    { {0.349f, 0.400f, 0.435f}, {0.620f, 0.690f, 0.733f}, {0.949f, 0.965f, 0.969f}, {0.992f, 0.996f, 0.992f}, {0.875f, 0.914f, 0.929f}, 0.30f, 0.66f, 0.72f, 0.70f, 0.0f, 0.50f, 0.15f },
    { {0.247f, 0.082f, 0.035f}, {0.706f, 0.322f, 0.157f}, {1.000f, 0.902f, 0.651f}, {1.000f, 0.886f, 0.478f}, {0.886f, 0.439f, 0.173f}, 0.42f, 0.30f, 0.52f, 0.55f, 1.0f, 0.65f, 0.20f },
    { {0.173f, 0.231f, 0.239f}, {0.333f, 0.486f, 0.518f}, {0.851f, 0.902f, 0.894f}, {0.957f, 0.980f, 0.973f}, {0.498f, 0.639f, 0.624f}, 0.16f, 0.26f, 0.72f, 1.00f, 0.0f, 0.50f, 0.10f },
    { {0.031f, 0.027f, 0.078f}, {0.165f, 0.055f, 0.110f}, {0.898f, 0.506f, 0.380f}, {0.902f, 0.373f, 0.224f}, {0.761f, 0.227f, 0.173f}, 0.52f, 0.50f, 0.46f, 0.45f, 0.0f, 0.35f, 0.80f },
    { {0.133f, 0.196f, 0.369f}, {0.498f, 0.725f, 0.745f}, {0.992f, 0.957f, 0.863f}, {1.000f, 0.910f, 0.604f}, {0.953f, 0.604f, 0.471f}, 0.14f, 0.50f, 0.18f, 0.50f, 0.0f, 1.00f, 0.50f },
};

static void theme_look(const float bg[3], const float bg_dim[3], const float surface[3], const float accent[3], const float accent_text[3], DreamLook *out) {
    for (int i = 0; i < 3; i++) {
        out->deep[i] = bg_dim[i] * 0.55f + bg[i] * 0.45f;
        out->mid[i] = bg[i] * 0.30f + surface[i] * 0.70f;
        out->light[i] = accent_text[i] * 0.72f + 0.28f;
        out->sun[i] = accent[i];
        out->hor[i] = out->light[i] * 0.65f + accent[i] * 0.35f;
    }
    out->hor_y = 0.42f;
    out->sun_x = 0.64f;
    out->sun_y = 0.32f;
    out->bokeh = 0.55f;
    out->vein = 0.0f;
    out->sun_str = 0.45f;
    out->under = 0.15f;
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
        fprintf(stderr, "bwall: shader compile failed: %s\n", log);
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
        fprintf(stderr, "bwall: program link failed: %s\n", log);
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

static int ppm_next_int(FILE *fp, int *out) {
    int c;
    for (;;) {
        c = fgetc(fp);
        if (c == EOF) return 0;
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {}
            continue;
        }
        if (c > ' ') break;
    }
    int v = 0;
    int n = 0;
    while (c != EOF && c > ' ') {
        if (c < '0' || c > '9') return 0;
        v = v * 10 + (c - '0');
        n++;
        c = fgetc(fp);
    }
    if (n == 0) return 0;
    *out = v;
    return 1;
}

static void load_dungeon_texture(InkField *f) {
    const char *env = getenv("BWALL_DUNGEON_TEXTURE");
    char path[1024];
    if (env != NULL && env[0] != '\0') {
        snprintf(path, sizeof path, "%s", env);
    } else {
        const char *home = getenv("HOME");
        snprintf(path, sizeof path, "%s/.local/share/dungeon/wallpaper.ppm", home != NULL ? home : "");
    }
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) return;
    char magic[3] = {0, 0, 0};
    if (fscanf(fp, "%2s", magic) != 1 || strcmp(magic, "P6") != 0) {
        fclose(fp);
        return;
    }
    int w = 0, h = 0, maxv = 0;
    if (!ppm_next_int(fp, &w) || !ppm_next_int(fp, &h) || !ppm_next_int(fp, &maxv) || w < 2 || h < 2 || maxv != 255) {
        fclose(fp);
        return;
    }
    size_t nbytes = (size_t)w * (size_t)h * 3u;
    unsigned char *pixels = malloc(nbytes);
    if (pixels == NULL) {
        fclose(fp);
        return;
    }
    if (fread(pixels, 1, nbytes, fp) != nbytes) {
        free(pixels);
        fclose(fp);
        return;
    }
    fclose(fp);
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    free(pixels);
    f->dungeon_tex = tex;
    f->dungeon_w = w;
    f->dungeon_h = h;
    f->has_dungeon_tex = 1;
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
    f->u_flow_time = glGetUniformLocation(f->program_liquid, "u_flow_time");
    f->u_energy = glGetUniformLocation(f->program_liquid, "u_energy");
    f->u_pulse = glGetUniformLocation(f->program_liquid, "u_pulse");
    f->u_seed = glGetUniformLocation(f->program_liquid, "u_seed");
    f->u_audio_level = glGetUniformLocation(f->program_liquid, "u_audio_level");
    f->u_audio_low = glGetUniformLocation(f->program_liquid, "u_audio_low");
    f->u_audio_high = glGetUniformLocation(f->program_liquid, "u_audio_high");
    f->u_perimeter = glGetUniformLocation(f->program_liquid, "u_perimeter");
    f->u_tempo = glGetUniformLocation(f->program_liquid, "u_tempo");
    f->u_heat = glGetUniformLocation(f->program_liquid, "u_heat");
    f->u_horizon = glGetUniformLocation(f->program_liquid, "u_horizon");
    f->u_pressure = glGetUniformLocation(f->program_liquid, "u_pressure");
    f->u_idle = glGetUniformLocation(f->program_liquid, "u_idle");
    f->u_media_active = glGetUniformLocation(f->program_liquid, "u_media_active");
    f->u_media_color = glGetUniformLocation(f->program_liquid, "u_media_color");
    f->u_workspace = glGetUniformLocation(f->program_liquid, "u_workspace");
    f->u_weather_a = glGetUniformLocation(f->program_liquid, "u_weather_a");
    f->u_weather_b = glGetUniformLocation(f->program_liquid, "u_weather_b");
    f->u_weather_blend = glGetUniformLocation(f->program_liquid, "u_weather_blend");
    f->u_deep = glGetUniformLocation(f->program_liquid, "u_deep");
    f->u_mid = glGetUniformLocation(f->program_liquid, "u_mid");
    f->u_light = glGetUniformLocation(f->program_liquid, "u_light");
    f->u_sun = glGetUniformLocation(f->program_liquid, "u_sun");
    f->u_horizon_col = glGetUniformLocation(f->program_liquid, "u_horizon_col");
    f->u_horizon_y = glGetUniformLocation(f->program_liquid, "u_horizon_y");
    f->u_sun_pos = glGetUniformLocation(f->program_liquid, "u_sun_pos");
    f->u_bokeh_amt = glGetUniformLocation(f->program_liquid, "u_bokeh_amt");
    f->u_vein = glGetUniformLocation(f->program_liquid, "u_vein");
    f->u_sun_str = glGetUniformLocation(f->program_liquid, "u_sun_str");
    f->u_under = glGetUniformLocation(f->program_liquid, "u_under");
    f->u_day_warm = glGetUniformLocation(f->program_liquid, "u_day_warm");
    f->u_day_cool = glGetUniformLocation(f->program_liquid, "u_day_cool");
    f->u_day_bright = glGetUniformLocation(f->program_liquid, "u_day_bright");
    f->u_pulse_pos = glGetUniformLocation(f->program_liquid, "u_pulse_pos");
    f->u_pulse_age = glGetUniformLocation(f->program_liquid, "u_pulse_age");
    f->u_pulse_str = glGetUniformLocation(f->program_liquid, "u_pulse_str");
    glUseProgram(f->program_blit);
    f->u_tex = glGetUniformLocation(f->program_blit, "u_tex");
    f->u_blit_time = glGetUniformLocation(f->program_blit, "u_time");
    f->u_blit_res = glGetUniformLocation(f->program_blit, "u_res");
    f->u_blit_dungeon = glGetUniformLocation(f->program_blit, "u_dungeon");
    f->u_blit_dungeon_tex = glGetUniformLocation(f->program_blit, "u_dungeon_tex");
    f->u_blit_dungeon_size = glGetUniformLocation(f->program_blit, "u_dungeon_size");
    f->u_blit_energy = glGetUniformLocation(f->program_blit, "u_energy");
    f->u_blit_audio_low = glGetUniformLocation(f->program_blit, "u_audio_low");
    f->u_blit_tempo = glGetUniformLocation(f->program_blit, "u_tempo");
    f->u_blit_heat = glGetUniformLocation(f->program_blit, "u_heat");
    f->u_blit_pressure = glGetUniformLocation(f->program_blit, "u_pressure");
    f->u_blit_idle = glGetUniformLocation(f->program_blit, "u_idle");
    f->u_blit_perimeter = glGetUniformLocation(f->program_blit, "u_perimeter");
    f->u_blit_pulse_pos = glGetUniformLocation(f->program_blit, "u_pulse_pos");
    f->u_blit_pulse_age = glGetUniformLocation(f->program_blit, "u_pulse_age");
    f->u_blit_pulse_str = glGetUniformLocation(f->program_blit, "u_pulse_str");
    f->u_blit_cold = glGetUniformLocation(f->program_blit, "u_cold");
    f->u_blit_warm = glGetUniformLocation(f->program_blit, "u_warm");
    f->u_blit_listen = glGetUniformLocation(f->program_blit, "u_listen");
    f->u_blit_bloodmoon = glGetUniformLocation(f->program_blit, "u_bloodmoon");
    f->u_blit_fx = glGetUniformLocation(f->program_blit, "u_fx");
    f->u_blit_lowbatt = glGetUniformLocation(f->program_blit, "u_lowbatt");
    f->u_blit_win_rect = glGetUniformLocation(f->program_blit, "u_win_rect");
    f->u_blit_win_on = glGetUniformLocation(f->program_blit, "u_win_on");
    f->u_blit_sleep = glGetUniformLocation(f->program_blit, "u_sleep");
    f->u_blit_wake = glGetUniformLocation(f->program_blit, "u_wake");
    glUseProgram(0);
    load_dungeon_texture(f);
    f->gl_ready = 1;
    fprintf(stderr, "bwall: GL ready (%s)\n", glGetString(GL_RENDERER));
}

static int ensure_fbo(InkField *f, int w, int h) {
    if (w < 8 || h < 8) return 0;
    int target_w = 1024;
    if (f->cur_idle > 0.45f || f->cur_tempo < 0.38f) target_w = 768;
    int fw = w < target_w ? w : target_w;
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
        fprintf(stderr, "bwall: framebuffer incomplete: 0x%x\n", status);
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
        fprintf(stderr, "bwall: no EGL display\n");
        return 0;
    }
    EGLint major = 0;
    EGLint minor = 0;
    if (!eglInitialize(f->egl_display, &major, &minor)) {
        fprintf(stderr, "bwall: eglInitialize failed: 0x%x\n", eglGetError());
        return 0;
    }
    if (!eglBindAPI(EGL_OPENGL_ES_API)) {
        fprintf(stderr, "bwall: eglBindAPI failed\n");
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
        fprintf(stderr, "bwall: no EGL config\n");
        return 0;
    }
    f->egl_window = wl_egl_window_create(f->surface, w, h);
    if (!f->egl_window) {
        fprintf(stderr, "bwall: wl_egl_window_create failed\n");
        return 0;
    }
    f->egl_surface = eglCreateWindowSurface(f->egl_display, f->egl_config, (EGLNativeWindowType)f->egl_window, NULL);
    if (f->egl_surface == EGL_NO_SURFACE) {
        fprintf(stderr, "bwall: eglCreateWindowSurface failed: 0x%x\n", eglGetError());
        return 0;
    }
    const EGLint ctx_attribs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
    f->egl_context = eglCreateContext(f->egl_display, f->egl_config, EGL_NO_CONTEXT, ctx_attribs);
    if (f->egl_context == EGL_NO_CONTEXT) {
        fprintf(stderr, "bwall: eglCreateContext failed: 0x%x\n", eglGetError());
        return 0;
    }
    if (!eglMakeCurrent(f->egl_display, f->egl_surface, f->egl_surface, f->egl_context)) {
        fprintf(stderr, "bwall: eglMakeCurrent failed: 0x%x\n", eglGetError());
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

static double color_cycle_hash(unsigned int k) {
    unsigned int x = k * 2654435761u;
    x ^= x >> 16;
    x *= 2246822519u;
    x ^= x >> 13;
    x *= 3266489917u;
    x ^= x >> 16;
    return (double)(x & 0xFFFFFFu) / 16777215.0;
}

static double color_cycle_angle(time_t t) {
    const double period = 420.0;
    double tt = (double)t;
    double phase = tt / period;
    double slot = floor(phase);
    double frac = phase - slot;
    double blend = (frac - 0.70) / 0.30;
    if (blend < 0.0) blend = 0.0;
    if (blend > 1.0) blend = 1.0;
    blend = blend * blend * (3.0 - 2.0 * blend);
    static const double palette[] = { -150.0, -95.0, -50.0, -10.0, 35.0, 75.0 };
    int n = (int)(sizeof(palette) / sizeof(palette[0]));
    int i0 = (int)floor(color_cycle_hash((unsigned int)slot) * (double)n) % n;
    int i1 = (int)floor(color_cycle_hash((unsigned int)(slot + 1.0)) * (double)n) % n;
    double a0 = palette[i0] * 3.14159265358979323846 / 180.0;
    double a1 = palette[i1] * 3.14159265358979323846 / 180.0;
    double diff = a1 - a0;
    if (diff > 3.14159265358979323846) diff -= 6.28318530717958647692;
    else if (diff < -3.14159265358979323846) diff += 6.28318530717958647692;
    return a0 + diff * blend;
}

static void hue_rotate_rgb(const float in[3], float out[3], double ang) {
    const double k = 0.57735026918962576451;
    double ca = cos(ang);
    double sa = sin(ang);
    double r = in[0];
    double g = in[1];
    double b = in[2];
    double dotk = k * (r + g + b);
    double rr = r * ca + k * (b - g) * sa + k * dotk * (1.0 - ca);
    double gg = g * ca + k * (r - b) * sa + k * dotk * (1.0 - ca);
    double bb = b * ca + k * (g - r) * sa + k * dotk * (1.0 - ca);
    if (rr < 0.0) rr = 0.0;
    if (rr > 1.0) rr = 1.0;
    if (gg < 0.0) gg = 0.0;
    if (gg > 1.0) gg = 1.0;
    if (bb < 0.0) bb = 0.0;
    if (bb > 1.0) bb = 1.0;
    out[0] = (float)rr;
    out[1] = (float)gg;
    out[2] = (float)bb;
}

static void frame_done(void *data, struct wl_callback *cb, uint32_t time) {
    (void)time;
    InkField *f = data;
    if (f->frame_cb == cb) f->frame_cb = NULL;
    wl_callback_destroy(cb);
    f->frame_ready = 1;
}

static const struct wl_callback_listener frame_listener = {
    .done = frame_done,
};

static float smooth_range(float edge0, float edge1, float x) {
    if (edge1 <= edge0) return x >= edge1 ? 1.0f : 0.0f;
    float t = (x - edge0) / (edge1 - edge0);
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return t * t * (3.0f - 2.0f * t);
}

static void day_atmosphere(float *warm, float *cool, float *bright) {
    time_t now = time(NULL);
    struct tm tmv;
    localtime_r(&now, &tmv);
    float h = (float)tmv.tm_hour + (float)tmv.tm_min / 60.0f + (float)tmv.tm_sec / 3600.0f;
    float day = smooth_range(5.0f, 7.5f, h) * (1.0f - smooth_range(17.5f, 20.0f, h));
    float evening = smooth_range(16.5f, 18.5f, h) * (1.0f - smooth_range(21.0f, 23.0f, h));
    float night = smooth_range(20.5f, 22.5f, h);
    float pre_dawn = 1.0f - smooth_range(5.0f, 7.0f, h);
    if (night > 0.0f || pre_dawn > 0.0f) {
        float n = night > pre_dawn ? night : pre_dawn;
        *cool = n;
    } else {
        *cool = 0.0f;
    }
    *warm = evening;
    *bright = day;
}

static int render_frame(InkField *f) {
    if (!f->gl_ready || f->egl_surface == EGL_NO_SURFACE) return 0;
    int64_t now = now_us();
    if (f->last_us == 0) f->last_us = now;
    float dt = (float)(now - f->last_us) / 1000000.0f;
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.25f) dt = 0.25f;
    f->last_us = now;
    day_atmosphere(&f->tgt_day_warm, &f->tgt_day_cool, &f->tgt_day_bright);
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
        f->cur_perimeter = f->tgt_perimeter;
        f->cur_tempo = f->tgt_tempo;
        f->cur_heat = f->tgt_heat;
        f->cur_horizon = f->tgt_horizon;
        f->cur_pressure = f->tgt_pressure;
        f->cur_idle = f->tgt_idle;
        f->cur_media_active = f->tgt_media_active;
        for (int i = 0; i < 3; i++) f->cur_media_color[i] = f->tgt_media_color[i];
        f->cur_workspace = f->tgt_workspace;
        f->weather_blend = 1.0f;
        f->cur_seed = f->tgt_seed;
        for (int i = 0; i < PULSE_SLOTS; i++) f->pulse_age[i] = -1.0f;
        f->slow_audio_level = 0.0f;
        f->slow_audio_low = 0.0f;
        f->slow_audio_high = 0.0f;
        f->cur_day_warm = f->tgt_day_warm;
        f->cur_day_cool = f->tgt_day_cool;
        f->cur_day_bright = f->tgt_day_bright;
        f->cur_dungeon = (f->tgt_look == 8 && f->has_dungeon_tex) ? 1.0f : 0.0f;
        f->cur_cold = f->tgt_cold;
        f->cur_warm = f->tgt_warm;
        f->cur_listen = f->tgt_listen;
        f->cur_bloodmoon = f->tgt_bloodmoon;
        f->cur_fx = f->tgt_fx;
        f->cur_lowbatt = f->tgt_lowbatt;
        for (int i = 0; i < 4; i++) f->cur_win[i] = f->tgt_win[i];
        f->cur_win_on = f->tgt_win_on;
        f->cur_sleep = f->tgt_sleep;
        f->wake_t = 0.0f;
        f->dirty = 0;
    } else {
        f->time_s += (double)dt;
        float k = 1.0f - expf(-dt * 0.35f);
        for (int i = 0; i < 3; i++) {
            f->cur_bg[i] += (f->tgt_bg[i] - f->cur_bg[i]) * k;
            f->cur_bg_dim[i] += (f->tgt_bg_dim[i] - f->cur_bg_dim[i]) * k;
            f->cur_surface[i] += (f->tgt_surface[i] - f->cur_surface[i]) * k;
            f->cur_accent[i] += (f->tgt_accent[i] - f->cur_accent[i]) * k;
            f->cur_accent_text[i] += (f->tgt_accent_text[i] - f->cur_accent_text[i]) * k;
        }
        f->cur_energy += (f->tgt_energy - f->cur_energy) * k;
        f->cur_pulse += (f->tgt_pulse - f->cur_pulse) * k;
        f->cur_perimeter += (f->tgt_perimeter - f->cur_perimeter) * (1.0f - expf(-dt * 0.7f));
        f->cur_tempo += (f->tgt_tempo - f->cur_tempo) * (1.0f - expf(-dt * 0.16f));
        f->cur_heat += (f->tgt_heat - f->cur_heat) * (1.0f - expf(-dt * 0.32f));
        f->cur_horizon += (f->tgt_horizon - f->cur_horizon) * (1.0f - expf(-dt * 0.20f));
        f->cur_pressure += (f->tgt_pressure - f->cur_pressure) * (1.0f - expf(-dt * 0.10f));
        f->cur_idle += (f->tgt_idle - f->cur_idle) * (1.0f - expf(-dt * 0.25f));
        f->cur_media_active += (f->tgt_media_active - f->cur_media_active) * (1.0f - expf(-dt * 0.22f));
        for (int i = 0; i < 3; i++) f->cur_media_color[i] += (f->tgt_media_color[i] - f->cur_media_color[i]) * (1.0f - expf(-dt * 0.22f));
        f->cur_workspace += (f->tgt_workspace - f->cur_workspace) * (1.0f - expf(-dt * 0.30f));
        if (f->weather_blend < 1.0f) {
            f->weather_blend += dt * 0.8f;
            if (f->weather_blend > 1.0f) f->weather_blend = 1.0f;
        }
        f->cur_seed = f->tgt_seed;
        f->cur_day_warm += (f->tgt_day_warm - f->cur_day_warm) * (1.0f - expf(-dt * 0.05f));
        f->cur_day_cool += (f->tgt_day_cool - f->cur_day_cool) * (1.0f - expf(-dt * 0.05f));
        f->cur_day_bright += (f->tgt_day_bright - f->cur_day_bright) * (1.0f - expf(-dt * 0.05f));
        float dung_target = (f->tgt_look == 8 && f->has_dungeon_tex) ? 1.0f : 0.0f;
        f->cur_dungeon += (dung_target - f->cur_dungeon) * (1.0f - expf(-dt * 0.8f));
        f->cur_cold += (f->tgt_cold - f->cur_cold) * (1.0f - expf(-dt * 0.22f));
        f->cur_warm += (f->tgt_warm - f->cur_warm) * (1.0f - expf(-dt * 0.22f));
        f->cur_listen += (f->tgt_listen - f->cur_listen) * (1.0f - expf(-dt * 0.22f));
        f->cur_bloodmoon += (f->tgt_bloodmoon - f->cur_bloodmoon) * (1.0f - expf(-dt * 0.10f));
        f->cur_fx += (f->tgt_fx - f->cur_fx) * (1.0f - expf(-dt * 0.6f));
        f->cur_lowbatt += (f->tgt_lowbatt - f->cur_lowbatt) * (1.0f - expf(-dt * 0.18f));
        for (int i = 0; i < 4; i++) f->cur_win[i] += (f->tgt_win[i] - f->cur_win[i]) * (1.0f - expf(-dt * 0.9f));
        f->cur_win_on += (f->tgt_win_on - f->cur_win_on) * (1.0f - expf(-dt * 0.9f));
        f->cur_sleep += (f->tgt_sleep - f->cur_sleep) * (1.0f - expf(-dt * 3.2f));
        if (f->wake_t > 0.0f) {
            f->wake_t -= dt * 0.42f;
            if (f->wake_t < 0.0f) f->wake_t = 0.0f;
        }
        for (int i = 0; i < PULSE_SLOTS; i++) {
            if (f->pulse_age[i] >= 0.0f) {
                f->pulse_age[i] += dt;
                if (f->pulse_age[i] > 16.0f) f->pulse_age[i] = -1.0f;
            }
        }
    }
    float audio_level = 0.0f;
    float audio_low = 0.0f;
    float audio_high = 0.0f;
    if (f->audio_lock_ready) {
        pthread_mutex_lock(&f->audio_lock);
        audio_level = f->audio_level;
        audio_low = f->audio_low;
        audio_high = f->audio_high;
        pthread_mutex_unlock(&f->audio_lock);
    }
    if (!f->frozen) {
        float ka = 1.0f - expf(-dt * 0.45f);
        f->slow_audio_level += (audio_level - f->slow_audio_level) * ka;
        f->slow_audio_low += (audio_low - f->slow_audio_low) * ka;
        f->slow_audio_high += (audio_high - f->slow_audio_high) * ka;
        f->flow_phase += dt * (0.0115f + 0.004f * f->cur_pulse) * f->cur_tempo * (1.0f + 0.04f * f->slow_audio_level);
    }
    int w = f->width;
    int h = f->height;
    if (!ensure_fbo(f, w, h)) return 0;
    if (!f->program_liquid || !f->program_blit) return 0;
    double cyc_ang = color_cycle_angle(time(NULL));
    float cyc_bg[3];
    float cyc_bg_dim[3];
    float cyc_surface[3];
    float cyc_accent[3];
    float cyc_accent_text[3];
    hue_rotate_rgb(f->cur_bg, cyc_bg, cyc_ang);
    hue_rotate_rgb(f->cur_bg_dim, cyc_bg_dim, cyc_ang);
    hue_rotate_rgb(f->cur_surface, cyc_surface, cyc_ang);
    hue_rotate_rgb(f->cur_accent, cyc_accent, cyc_ang);
    hue_rotate_rgb(f->cur_accent_text, cyc_accent_text, cyc_ang);
    DreamLook want;
    if (f->tgt_look >= 1 && f->tgt_look <= 7) {
        want = DREAM_LOOKS[f->tgt_look - 1];
    } else {
        theme_look(cyc_bg, cyc_bg_dim, cyc_surface, cyc_accent, cyc_accent_text, &want);
    }
    float lk = f->frozen ? 1.0f : (1.0f - expf(-dt * 0.06f));
    for (int i = 0; i < 3; i++) {
        f->cur_deep[i] += (want.deep[i] - f->cur_deep[i]) * lk;
        f->cur_mid[i] += (want.mid[i] - f->cur_mid[i]) * lk;
        f->cur_light[i] += (want.light[i] - f->cur_light[i]) * lk;
        f->cur_sun[i] += (want.sun[i] - f->cur_sun[i]) * lk;
        f->cur_hor[i] += (want.hor[i] - f->cur_hor[i]) * lk;
    }
    f->cur_hor_y += (want.hor_y - f->cur_hor_y) * lk;
    f->cur_sun_x += (want.sun_x - f->cur_sun_x) * lk;
    f->cur_sun_y += (want.sun_y - f->cur_sun_y) * lk;
    f->cur_bokeh += (want.bokeh - f->cur_bokeh) * lk;
    f->cur_vein += (want.vein - f->cur_vein) * lk;
    f->cur_sun_str += (want.sun_str - f->cur_sun_str) * lk;
    f->cur_under += (want.under - f->cur_under) * lk;
    glBindFramebuffer(GL_FRAMEBUFFER, f->fbo);
    glViewport(0, 0, f->fbo_w, f->fbo_h);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glUseProgram(f->program_liquid);
    glUniform2f(f->u_res, (float)f->fbo_w, (float)f->fbo_h);
    glUniform1f(f->u_time, (float)f->time_s);
    glUniform1f(f->u_flow_time, f->flow_phase);
    glUniform1f(f->u_energy, f->cur_energy);
    glUniform1f(f->u_pulse, f->cur_pulse);
    glUniform1f(f->u_seed, f->cur_seed);
    glUniform1f(f->u_audio_level, f->slow_audio_level);
    glUniform1f(f->u_audio_low, f->slow_audio_low);
    glUniform1f(f->u_audio_high, f->slow_audio_high);
    glUniform1f(f->u_perimeter, f->cur_perimeter);
    glUniform1f(f->u_tempo, f->cur_tempo);
    glUniform1f(f->u_heat, f->cur_heat);
    glUniform1f(f->u_horizon, f->cur_horizon);
    glUniform1f(f->u_pressure, f->cur_pressure);
    glUniform1f(f->u_idle, f->cur_idle);
    glUniform1f(f->u_media_active, f->cur_media_active);
    glUniform3fv(f->u_media_color, 1, f->cur_media_color);
    glUniform1f(f->u_workspace, f->cur_workspace);
    glUniform1f(f->u_weather_a, (float)f->weather_a);
    glUniform1f(f->u_weather_b, (float)f->weather_b);
    glUniform1f(f->u_weather_blend, f->weather_blend * f->weather_blend * (3.0f - 2.0f * f->weather_blend));
    glUniform3fv(f->u_deep, 1, f->cur_deep);
    glUniform3fv(f->u_mid, 1, f->cur_mid);
    glUniform3fv(f->u_light, 1, f->cur_light);
    glUniform3fv(f->u_sun, 1, f->cur_sun);
    glUniform3fv(f->u_horizon_col, 1, f->cur_hor);
    glUniform1f(f->u_horizon_y, f->cur_hor_y);
    glUniform2f(f->u_sun_pos, f->cur_sun_x, f->cur_sun_y);
    glUniform1f(f->u_bokeh_amt, f->cur_bokeh);
    glUniform1f(f->u_vein, f->cur_vein);
    glUniform1f(f->u_sun_str, f->cur_sun_str);
    glUniform1f(f->u_under, f->cur_under);
    glUniform1f(f->u_day_warm, f->cur_day_warm);
    glUniform1f(f->u_day_cool, f->cur_day_cool);
    glUniform1f(f->u_day_bright, f->cur_day_bright);
    for (int i = 0; i < PULSE_SLOTS; i++) {
        glUniform2f(f->u_pulse_pos + i, f->pulse_x[i], f->pulse_y[i]);
        glUniform1f(f->u_pulse_age + i, f->pulse_age[i]);
        glUniform1f(f->u_pulse_str + i, f->pulse_str[i]);
    }
    glBindVertexArray(f->vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, w, h);
    glUseProgram(f->program_blit);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, f->fbo_tex);
    glUniform1i(f->u_tex, 0);
    glUniform1f(f->u_blit_time, (float)f->time_s);
    glUniform2f(f->u_blit_res, (float)w, (float)h);
    glUniform1f(f->u_blit_dungeon, f->cur_dungeon);
    glUniform2f(f->u_blit_dungeon_size, (float)(f->dungeon_w > 0 ? f->dungeon_w : 3440), (float)(f->dungeon_h > 0 ? f->dungeon_h : 1440));
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, f->has_dungeon_tex ? f->dungeon_tex : 0);
    glUniform1i(f->u_blit_dungeon_tex, 1);
    glActiveTexture(GL_TEXTURE0);
    glUniform1f(f->u_blit_energy, f->cur_energy);
    glUniform1f(f->u_blit_audio_low, f->slow_audio_low);
    glUniform1f(f->u_blit_tempo, f->cur_tempo);
    glUniform1f(f->u_blit_heat, f->cur_heat);
    glUniform1f(f->u_blit_pressure, f->cur_pressure);
    glUniform1f(f->u_blit_idle, f->cur_idle);
    glUniform1f(f->u_blit_perimeter, f->cur_perimeter);
    for (int i = 0; i < PULSE_SLOTS; i++) {
        glUniform2f(f->u_blit_pulse_pos + i, f->pulse_x[i], f->pulse_y[i]);
        glUniform1f(f->u_blit_pulse_age + i, f->pulse_age[i]);
        glUniform1f(f->u_blit_pulse_str + i, f->pulse_str[i]);
    }
    glUniform1f(f->u_blit_cold, f->cur_cold);
    glUniform1f(f->u_blit_warm, f->cur_warm);
    glUniform1f(f->u_blit_listen, f->cur_listen);
    glUniform1f(f->u_blit_bloodmoon, f->cur_bloodmoon);
    glUniform1f(f->u_blit_fx, f->cur_fx);
    glUniform1f(f->u_blit_lowbatt, f->cur_lowbatt);
    float win_rect[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    if (w > 0 && h > 0) {
        float x0 = f->cur_win[0] / (float)w;
        float y0 = 1.0f - (f->cur_win[1] + f->cur_win[3]) / (float)h;
        float x1 = (f->cur_win[0] + f->cur_win[2]) / (float)w;
        float y1 = 1.0f - f->cur_win[1] / (float)h;
        if (x0 < 0.0f) x0 = 0.0f;
        if (y0 < 0.0f) y0 = 0.0f;
        if (x1 > 1.0f) x1 = 1.0f;
        if (y1 > 1.0f) y1 = 1.0f;
        win_rect[0] = x0; win_rect[1] = y0; win_rect[2] = x1; win_rect[3] = y1;
    }
    glUniform4fv(f->u_blit_win_rect, 1, win_rect);
    glUniform1f(f->u_blit_win_on, f->cur_win_on);
    glUniform1f(f->u_blit_sleep, f->cur_sleep);
    glUniform1f(f->u_blit_wake, f->wake_t);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glUseProgram(0);
    if (f->frame_cb == NULL && f->surface != NULL) {
        f->frame_cb = wl_surface_frame(f->surface);
        if (f->frame_cb != NULL) wl_callback_add_listener(f->frame_cb, &frame_listener, f);
    }
    f->frame_ready = 0;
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

typedef struct {
    pa_mainloop *ml;
    pa_context *ctx;
    char *sink;
    int done;
} InkSinkQuery;

static void ink_server_info_cb(pa_context *c, const pa_server_info *info, void *userdata) {
    (void)c;
    InkSinkQuery *q = userdata;
    if (info != NULL && info->default_sink_name != NULL) {
        q->sink = strdup(info->default_sink_name);
    }
    q->done = 1;
}

static char *ink_default_monitor(void) {
    InkSinkQuery q = {0};
    q.ml = pa_mainloop_new();
    if (q.ml == NULL) return NULL;
    q.ctx = pa_context_new(pa_mainloop_get_api(q.ml), "bwall");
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
        if (st == PA_CONTEXT_READY) { ready = 1; break; }
        if (!PA_CONTEXT_IS_GOOD(st)) break;
        if (pa_mainloop_iterate(q.ml, 1, NULL) < 0) break;
    }
    if (ready) {
        pa_operation *op = pa_context_get_server_info(q.ctx, ink_server_info_cb, &q);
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
    if (q.sink == NULL) return NULL;
    size_t n = strlen(q.sink) + 9u;
    char *mon = malloc(n);
    if (mon == NULL) {
        free(q.sink);
        return NULL;
    }
    snprintf(mon, n, "%s.monitor", q.sink);
    free(q.sink);
    return mon;
}

static void ink_sleep_ms(int ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    while (nanosleep(&ts, &ts) != 0 && errno == EINTR) {}
}

static float ink_audio_curve(float rms, float gain) {
    float v = rms * gain;
    if (!isfinite(v) || v <= 0.0f) return 0.0f;
    if (v > 1.0f) v = 1.0f;
    return powf(v, 0.65f);
}

static float ink_smooth(float cur, float target, float att, float rel) {
    if (target > cur) return target + (cur - target) * att;
    return target + (cur - target) * rel;
}

static void *ink_audio_thread(void *arg) {
    InkField *f = arg;
    const int rate = 48000;
    const int samples = 1024;
    const float dt = (float)samples / (float)rate;
    const float att_fast = expf(-dt / 0.055f);
    const float rel_slow = expf(-dt / 0.42f);
    const float rel_low = expf(-dt / 0.65f);
    const float att_high = expf(-dt / 0.040f);
    const float a_low = 1.0f - expf(-2.0f * 3.14159265f * 160.0f / (float)rate);
    const float a_mid = 1.0f - expf(-2.0f * 3.14159265f * 2600.0f / (float)rate);
    int16_t buf[1024];
    pa_sample_spec ss;
    ss.format = PA_SAMPLE_S16LE;
    ss.rate = (uint32_t)rate;
    ss.channels = 1;
    pa_buffer_attr attr;
    attr.maxlength = (uint32_t)-1;
    attr.tlength = (uint32_t)-1;
    attr.prebuf = (uint32_t)-1;
    attr.minreq = (uint32_t)-1;
    attr.fragsize = (uint32_t)(samples * 2);

    while (!f->audio_stop) {
        char *mon = NULL;
        const char *env_src = getenv("BWALL_AUDIO_SOURCE");
        if (env_src != NULL && env_src[0] != '\0') {
            mon = strdup(env_src);
        } else {
            mon = ink_default_monitor();
        }
        if (mon == NULL) {
            for (int i = 0; i < 20 && !f->audio_stop; i++) ink_sleep_ms(100);
            continue;
        }
        int perr = 0;
        pa_simple *s = pa_simple_new(NULL, "bwall", PA_STREAM_RECORD, mon, "Ink Field",
                                     &ss, NULL, &attr, &perr);
        free(mon);
        if (s == NULL) {
            for (int i = 0; i < 20 && !f->audio_stop; i++) ink_sleep_ms(100);
            continue;
        }
        float level = 0.0f;
        float low = 0.0f;
        float high = 0.0f;
        float lp_low = 0.0f;
        float lp_mid = 0.0f;
        while (!f->audio_stop) {
            if (pa_simple_read(s, buf, sizeof buf, &perr) < 0) break;
            float sum_sq = 0.0f;
            float low_sq = 0.0f;
            float high_sq = 0.0f;
            for (int i = 0; i < samples; i++) {
                float x = (float)buf[i] / 32768.0f;
                lp_low += a_low * (x - lp_low);
                float band_in = x - lp_low;
                lp_mid += a_mid * (band_in - lp_mid);
                float hp = band_in - lp_mid;
                sum_sq += x * x;
                low_sq += lp_low * lp_low;
                high_sq += hp * hp;
            }
            float inv = 1.0f / (float)samples;
            float t_level = ink_audio_curve(sqrtf(sum_sq * inv), 4.0f);
            float t_low = ink_audio_curve(sqrtf(low_sq * inv), 7.0f);
            float t_high = ink_audio_curve(sqrtf(high_sq * inv), 18.0f);
            level = ink_smooth(level, t_level, att_fast, rel_slow);
            low = ink_smooth(low, t_low, att_fast, rel_low);
            high = ink_smooth(high, t_high, att_high, rel_slow);
            if (f->audio_lock_ready) {
                pthread_mutex_lock(&f->audio_lock);
                f->audio_level = level;
                f->audio_low = low;
                f->audio_high = high;
                pthread_mutex_unlock(&f->audio_lock);
            }
        }
        pa_simple_free(s);
        if (f->audio_lock_ready) {
            pthread_mutex_lock(&f->audio_lock);
            f->audio_level *= 0.5f;
            f->audio_low *= 0.5f;
            f->audio_high *= 0.5f;
            pthread_mutex_unlock(&f->audio_lock);
        }
        for (int i = 0; i < 20 && !f->audio_stop; i++) ink_sleep_ms(100);
    }
    return NULL;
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
    f->cur_perimeter = 0.0f;
    f->tgt_perimeter = 0.0f;
    f->cur_tempo = 1.0f;
    f->tgt_tempo = 1.0f;
    f->cur_heat = 0.0f;
    f->tgt_heat = 0.0f;
    f->cur_horizon = 0.0f;
    f->tgt_horizon = 0.0f;
    f->cur_pressure = 0.0f;
    f->tgt_pressure = 0.0f;
    f->cur_idle = 0.0f;
    f->tgt_idle = 0.0f;
    f->cur_media_active = 0.0f;
    f->tgt_media_active = 0.0f;
    f->cur_media_color[0] = 0.0f; f->cur_media_color[1] = 0.0f; f->cur_media_color[2] = 0.0f;
    f->tgt_media_color[0] = 0.0f; f->tgt_media_color[1] = 0.0f; f->tgt_media_color[2] = 0.0f;
    f->cur_workspace = 0.0f;
    f->tgt_workspace = 0.0f;
    f->weather_a = 1;
    f->weather_b = 1;
    f->weather_blend = 1.0f;
    f->flow_phase = 0.0f;
    f->cur_seed = 17.0f;
    f->tgt_seed = 17.0f;
    f->seed_locked = 0;
    f->tgt_look = 0;
    f->cur_dungeon = 0.0f;
    f->cur_cold = 0.0f; f->tgt_cold = 0.0f;
    f->cur_warm = 0.0f; f->tgt_warm = 0.0f;
    f->cur_listen = 0.0f; f->tgt_listen = 0.0f;
    f->cur_bloodmoon = 0.0f; f->tgt_bloodmoon = 0.0f;
    f->cur_fx = 1.0f; f->tgt_fx = 1.0f;
    f->cur_lowbatt = 0.0f; f->tgt_lowbatt = 0.0f;
    for (int i = 0; i < 4; i++) { f->cur_win[i] = 0.0f; f->tgt_win[i] = 0.0f; }
    f->cur_win_on = 0.0f; f->tgt_win_on = 0.0f;
    f->cur_sleep = 0.0f; f->tgt_sleep = 0.0f;
    f->wake_t = 0.0f;
    DreamLook init_look;
    theme_look(f->cur_bg, f->cur_bg_dim, f->cur_surface, f->cur_accent, f->cur_accent_text, &init_look);
    for (int i = 0; i < 3; i++) {
        f->cur_deep[i] = init_look.deep[i];
        f->cur_mid[i] = init_look.mid[i];
        f->cur_light[i] = init_look.light[i];
        f->cur_sun[i] = init_look.sun[i];
        f->cur_hor[i] = init_look.hor[i];
    }
    f->cur_hor_y = init_look.hor_y;
    f->cur_sun_x = init_look.sun_x;
    f->cur_sun_y = init_look.sun_y;
    f->cur_bokeh = init_look.bokeh;
    f->cur_vein = init_look.vein;
    f->cur_sun_str = init_look.sun_str;
    f->cur_under = init_look.under;
    f->slow_audio_level = 0.0f;
    f->slow_audio_low = 0.0f;
    f->slow_audio_high = 0.0f;
    f->pulse_next = 0;
    for (int i = 0; i < PULSE_SLOTS; i++) {
        f->pulse_x[i] = 0.5f;
        f->pulse_y[i] = 0.5f;
        f->pulse_age[i] = -1.0f;
        f->pulse_str[i] = 0.0f;
    }
    f->rng = 0x9E3779B97F4A7C15ULL ^ (uint64_t)now_us();
    if (f->rng == 0) f->rng = 0x9E3779B97F4A7C15ULL;
    f->frozen = 0;
    f->suspended = 0;
    f->dirty = 1;
    f->width = 3440;
    f->height = 1440;
    f->display = wl_display_connect(NULL);
    if (!f->display) {
        fprintf(stderr, "bwall: cannot connect to Wayland\n");
        free(f);
        return NULL;
    }
    f->registry = wl_display_get_registry(f->display);
    wl_registry_add_listener(f->registry, &registry_listener, f);
    if (wl_display_roundtrip(f->display) < 0 || wl_display_roundtrip(f->display) < 0) {
        fprintf(stderr, "bwall: Wayland registry roundtrip failed\n");
        wl_display_disconnect(f->display);
        free(f);
        return NULL;
    }
    if (!f->compositor || !f->layer_shell) {
        fprintf(stderr, "bwall: compositor lacks wl_compositor or zwlr_layer_shell_v1\n");
        wl_display_disconnect(f->display);
        free(f);
        return NULL;
    }
    f->surface = wl_compositor_create_surface(f->compositor);
    f->layer_surface = zwlr_layer_shell_v1_get_layer_surface(
        f->layer_shell, f->surface, NULL, ZWLR_LAYER_SHELL_V1_LAYER_BACKGROUND, "bwall");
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
    if (pthread_mutex_init(&f->audio_lock, NULL) == 0) {
        f->audio_lock_ready = 1;
        const char *audio_env = getenv("BWALL_AUDIO");
        if (audio_env == NULL || strcmp(audio_env, "0") != 0) {
            if (pthread_create(&f->audio_thread, NULL, ink_audio_thread, f) == 0) {
                f->audio_thread_started = 1;
            }
        }
    }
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

void bw_set_look(void *handle, int look) {
    InkField *f = handle;
    if (!f) return;
    if (look < 0) look = 0;
    if (look > 8) look = 8;
    if (look == f->tgt_look) return;
    f->tgt_look = look;
    f->dirty = 1;
}

void bw_set_media(void *handle, int active, unsigned int color) {
    InkField *f = handle;
    if (!f) return;
    int on = active ? 1 : 0;
    float next[3];
    if (color == 0u) {
        for (int i = 0; i < 3; i++) next[i] = f->tgt_accent[i];
    } else {
        unpack_color(color, next);
    }
    int changed = (on != (int)lroundf(f->tgt_media_active));
    if (!changed && on) {
        for (int i = 0; i < 3; i++) {
            if (fabsf(next[i] - f->tgt_media_color[i]) > 0.003f) { changed = 1; break; }
        }
    }
    f->tgt_media_active = on ? 1.0f : 0.0f;
    for (int i = 0; i < 3; i++) f->tgt_media_color[i] = next[i];
    if (changed) f->dirty = 1;
}

void bw_set_workspace(void *handle, float workspace) {
    InkField *f = handle;
    if (!f) return;
    if (!isfinite(workspace)) workspace = 0.0f;
    if (workspace < 0.0f) workspace = 0.0f;
    if (workspace > 1.0f) workspace = 1.0f;
    if (fabsf(workspace - f->tgt_workspace) < 0.0005f) return;
    f->tgt_workspace = workspace;
    f->dirty = 1;
}

void bw_set_weather(void *handle, int weather) {
    InkField *f = handle;
    if (!f) return;
    if (weather < 0) weather = 0;
    if (weather > 10) weather = 10;
    if (weather == f->weather_b) return;
    f->weather_a = f->weather_b;
    f->weather_b = weather;
    f->weather_blend = 0.0f;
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
        f->frame_ready = 1;
    }
}

void bw_set_suspended(void *handle, int suspended) {
    InkField *f = handle;
    if (!f) return;
    int next = suspended ? 1 : 0;
    if (f->suspended == next) return;
    f->suspended = next;
    if (!next) {
        f->last_us = 0;
        f->frame_ready = 1;
    }
    f->dirty = 1;
}

void bw_set_scene(void *handle, float tempo, float heat, float horizon, float pressure, float idle) {
    InkField *f = handle;
    if (!f) return;
    if (!isfinite(tempo)) tempo = 1.0f;
    if (!isfinite(heat)) heat = 0.0f;
    if (!isfinite(horizon)) horizon = 0.0f;
    if (!isfinite(pressure)) pressure = 0.0f;
    if (!isfinite(idle)) idle = 0.0f;
    if (tempo < 0.12f) tempo = 0.12f;
    if (tempo > 1.25f) tempo = 1.25f;
    if (heat < 0.0f) heat = 0.0f;
    if (heat > 1.0f) heat = 1.0f;
    if (horizon < 0.0f) horizon = 0.0f;
    if (horizon > 1.0f) horizon = 1.0f;
    if (pressure < 0.0f) pressure = 0.0f;
    if (pressure > 1.0f) pressure = 1.0f;
    if (idle < 0.0f) idle = 0.0f;
    if (idle > 1.0f) idle = 1.0f;
    f->tgt_tempo = tempo;
    f->tgt_heat = heat;
    f->tgt_horizon = horizon;
    f->tgt_pressure = pressure;
    f->tgt_idle = idle;
    f->dirty = 1;
}

void bw_set_cathedral(void *handle, int context, int low_battery, float blood_moon, float fx) {
    InkField *f = handle;
    if (!f) return;
    float cold = context == 1 ? 1.0f : 0.0f;
    float warm = context == 2 ? 1.0f : (context == 3 ? 0.72f : (context == 4 ? 0.42f : 0.0f));
    float listen = context == 3 ? 1.0f : 0.0f;
    if (!isfinite(blood_moon)) blood_moon = 0.0f;
    if (blood_moon < 0.0f) blood_moon = 0.0f;
    if (blood_moon > 1.0f) blood_moon = 1.0f;
    if (!isfinite(fx)) fx = 1.0f;
    if (fx < 0.0f) fx = 0.0f;
    if (fx > 1.6f) fx = 1.6f;
    f->tgt_cold = cold;
    f->tgt_warm = warm;
    f->tgt_listen = listen;
    f->tgt_lowbatt = low_battery ? 1.0f : 0.0f;
    f->tgt_bloodmoon = blood_moon;
    f->tgt_fx = fx;
    f->dirty = 1;
}

void bw_set_window(void *handle, int present, float x, float y, float w, float h) {
    InkField *f = handle;
    if (!f) return;
    if (!present || !isfinite(x) || !isfinite(y) || !isfinite(w) || !isfinite(h) || w <= 0.0f || h <= 0.0f) {
        if (f->tgt_win_on != 0.0f) { f->tgt_win_on = 0.0f; f->dirty = 1; }
        return;
    }
    f->tgt_win[0] = x;
    f->tgt_win[1] = y;
    f->tgt_win[2] = w;
    f->tgt_win[3] = h;
    f->tgt_win_on = 1.0f;
    f->dirty = 1;
}

void bw_set_sleep(void *handle, int sleeping) {
    InkField *f = handle;
    if (!f) return;
    float next = sleeping ? 1.0f : 0.0f;
    if (f->tgt_sleep > 0.5f && next < 0.5f) f->wake_t = 1.0f;
    if (f->tgt_sleep == next) return;
    f->tgt_sleep = next;
    f->last_us = 0;
    f->frame_ready = 1;
    f->dirty = 1;
}

void bw_set_perimeter(void *handle, float level) {
    InkField *f = handle;
    if (!f) return;
    if (!isfinite(level)) level = 0.0f;
    if (level < 0.0f) level = 0.0f;
    if (level > 1.0f) level = 1.0f;
    if (fabsf(level - f->tgt_perimeter) < 0.0005f) return;
    f->tgt_perimeter = level;
    f->dirty = 1;
}

void bw_pulse(void *handle, float strength) {
    InkField *f = handle;
    if (!f || f->frozen) return;
    if (!isfinite(strength)) strength = 0.5f;
    if (strength < 0.0f) strength = 0.0f;
    if (strength > 1.0f) strength = 1.0f;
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
    int slot = f->pulse_next;
    f->pulse_next = (f->pulse_next + 1) % PULSE_SLOTS;
    f->pulse_x[slot] = (float)(0.14 + 0.72 * u1);
    f->pulse_y[slot] = (float)(0.14 + 0.72 * u2);
    f->pulse_str[slot] = strength;
    f->pulse_age[slot] = 0.0f;
}

int bw_pump(void *handle) {
    InkField *f = handle;
    if (!f || f->closed) return 0;
    if (f->suspended) {
        wayland_pump(f, 100);
        return f->closed ? 0 : 1;
    }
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
    int timeout_ms = f->frame_ready ? 0 : 50;
    wayland_pump(f, timeout_ms);
    if (f->closed) return 0;
    if (f->configured && f->egl_surface == EGL_NO_SURFACE) {
        if (!init_egl(f)) {
            f->closed = 1;
            return 0;
        }
        f->frame_ready = 1;
    }
    if (f->egl_surface != EGL_NO_SURFACE && f->frame_ready) {
        render_frame(f);
    }
    return f->closed ? 0 : 1;
}

void bw_destroy(void *handle) {
    InkField *f = handle;
    if (!f) return;
    if (f->audio_thread_started) {
        f->audio_stop = 1;
        pthread_join(f->audio_thread, NULL);
        f->audio_thread_started = 0;
    }
    if (f->audio_lock_ready) {
        pthread_mutex_destroy(&f->audio_lock);
        f->audio_lock_ready = 0;
    }
    if (f->dungeon_tex != 0) {
        glDeleteTextures(1, &f->dungeon_tex);
        f->dungeon_tex = 0;
    }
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
