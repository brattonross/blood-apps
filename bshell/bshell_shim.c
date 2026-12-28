#define _POSIX_C_SOURCE 200809L
#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <pango/pangocairo.h>
#include <gdk/gdkkeysyms.h>
#include <gio/gio.h>
#include <gio/gunixsocketaddress.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <poll.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BSH_PI 3.14159265358979323846

typedef struct {
    int r;
    int g;
    int b;
} BshColor;

typedef struct {
    GtkWidget *window;
    GtkWidget *area;
    char *left;
    char *center;
    char *right;
    char *font;
    double accent_r;
    double accent_g;
    double accent_b;
    int closed;
    int height;
    char *font_family;
    int font_size;
    BshColor bg;
    BshColor fg;
    BshColor muted;
    BshColor accent;
    BshColor accent_fg;
    BshColor alert;
    BshColor surface;
    BshColor border;
    BshColor pill_idle_text;
    BshColor bar_fill;
    GtkCssProvider *css;
    GtkWidget *bar_bg;
    GtkWidget *card_bgs[8];
    int card_bg_count;
    GtkWidget *clock_date_label;
    GtkWidget *clock_slash_label;
    GtkWidget *clock_time_label;
    GtkWidget *ws_canvas;
    char ws_visible[11];
    int ws_hover;
    double ws_blob_cx;
    double ws_blob_w;
    double ws_blob_target_cx;
    double ws_blob_target_w;
    double ws_blob_vel_c;
    double ws_blob_vel_w;
    double ws_blob_wobble;
    double ws_blob_phase;
    int ws_has_blob;
    guint ws_anim_timer;
    int ws_active;
    gint64 ws_optimistic_until;
    char ws_mask[16];
    GtkWidget *submap_pill;
    GtkWidget *submap_label;
    GtkWidget *battery_box;
    GtkWidget *battery_label;
    GtkWidget *clock_btn;
    GtkWidget *deck_window;
    GtkWidget *deck_stack;
    GtkWidget *deck_tabs[3];
    GtkWidget *cal_page;
    GtkWidget *ctl_page;
    GtkWidget *media_page;
    int deck_open;
    int deck_tab;
    GtkWidget *cal_date_label;
    GtkWidget *weather_icon_label;
    GtkWidget *weather_temp_label;
    GtkWidget *weather_desc_label;
    GtkWidget *weather_hl_label;
    GtkWidget *fact_labels[4];
    GtkWidget *cal_month_label;
    GtkWidget *cal_day_labels[42];
    int cal_view_year;
    int cal_view_month;
    GtkWidget *wifi_tile;
    GtkWidget *wifi_icon;
    GtkWidget *wifi_status;
    GtkWidget *bt_tile;
    GtkWidget *bt_icon;
    GtkWidget *bt_status;
    GtkWidget *ts_dot;
    GtkWidget *ts_status;
    GtkWidget *vol_icon;
    GtkWidget *vol_pct;
    GtkWidget *vol_scale;
    GtkWidget *mic_tile;
    GtkWidget *mic_icon;
    GtkWidget *mic_status;
    GtkWidget *media_title;
    GtkWidget *media_artist;
    GtkWidget *media_play;
    GtkWidget *media_art_stack;
    GtkWidget *media_art_pic;
    GtkWidget *media_ctl;
    GtkWidget *media_progress;
    GtkWidget *media_pos_label;
    GtkWidget *media_len_label;
    GtkWidget *sys_cpu_label;
    GtkWidget *sys_mem_label;
    GtkWidget *sys_temp_label;
    GtkWidget *sys_sparks[3];
    double sys_hist[3][32];
    int sys_hist_len[3];
    int sys_hist_pos[3];
    char *media_art_path;
    char *clock_date_text;
    char *clock_time_text;
    char *cal_date_source;
    guint audio_feedback_timer;
    int audio_feedback_active;
    int audio_have_last;
    int audio_last_volume;
    int audio_last_muted;
    int audio_last_mic_muted;
    GtkWidget *placard_window;
    GtkWidget *placard_bg;
    GtkWidget *placard_kicker;
    GtkWidget *placard_title;
    GtkWidget *placard_sub;
    GtkWidget *placard_meta;
    int ws_windows;
    int ws_windows_known;
    int placard_shown;
    int placard_hide;
    GtkWidget *sess_window;
    GtkWidget *sess_card;
    GtkWidget *sess_buttons[5];
    GtkWidget *sess_labels[5];
    int sess_pending;
    guint sess_timer;
    int sess_open;
    int monitor_width;
    int monitor_height;
    int updating;
    int events[64];
    int event_head;
    int event_count;
    GSocketListener *listener;
    GCancellable *ipc_cancel;
    char socket_path[256];
    int destroying;
    double energy;
    double pulse;
    double seed;
    int attune_on;
    int reduced;
    char context[32];
    char mood[24];
    double sky_elevation;
    double sky_warmth;
    double sky_saturation;
    double sky_lightness;
    double sky_accent;
    int posture;
    int bar_hover;
    double posture_vis;
    guint vis_timer;
    GtkWidget *bar_content;
    GtkWidget *sky_arc;
    char *hypr_socket;
    GThread *hypr_thread;
    gint hypr_stop;
    gint hypr_dirty;
    gint hypr_active_new;
} Bshell;

enum {
    EV_NONE = 0,
    EV_WORKSPACE = 1,
    EV_CLOSE_ALL = 2,
    EV_CAL_TOGGLE = 3,
    EV_CAL_OPEN = 4,
    EV_CAL_CLOSE = 5,
    EV_CTL_TOGGLE = 6,
    EV_CTL_OPEN = 7,
    EV_CTL_CLOSE = 8,
    EV_SESSION_TOGGLE = 9,
    EV_SESSION_OPEN = 10,
    EV_SESSION_CLOSE = 11,
    EV_WEATHER_REFRESH = 12,
    EV_BT_TOGGLE = 13,
    EV_WIFI_TOGGLE = 14,
    EV_VOLUME_SET = 15,
    EV_MIC_TOGGLE = 16,
    EV_MEDIA_PREV = 17,
    EV_MEDIA_TOGGLE = 18,
    EV_MEDIA_NEXT = 19,
    EV_SESSION_ACTION = 20,
    EV_DECK_TAB = 21,
    EV_DECK_CLOSE = 22,
    EV_HYPR_REFRESH = 23,
};

static const char *DEFAULT_ICON_FONT = "OpenMono Nerd 18";

static void start_hypr_watcher(Bshell *b);
static void apply_workspace_state(Bshell *b);
static void apply_placard(Bshell *b);
static void refresh_placard_text(Bshell *b);
static GtkWidget *make_label(const char *text, const char *cls);

static void set_err(char *err, size_t cap, const char *msg) {
    if (err == NULL || cap == 0) return;
    snprintf(err, cap, "%s", msg ? msg : "unknown error");
}

static char *dup_slice(const unsigned char *s, size_t len) {
    if (s == NULL) return NULL;
    char *out = malloc(len + 1u);
    if (out == NULL) return NULL;
    if (len > 0) memcpy(out, s, len);
    out[len] = '\0';
    return out;
}

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static BshColor parse_hex(const char *s, BshColor fallback) {
    if (s == NULL) return fallback;
    if (*s == '#') s++;
    if (strlen(s) < 6u) return fallback;
    int r1 = hex_val(s[0]), r2 = hex_val(s[1]);
    int g1 = hex_val(s[2]), g2 = hex_val(s[3]);
    int b1 = hex_val(s[4]), b2 = hex_val(s[5]);
    if (r1 < 0 || r2 < 0 || g1 < 0 || g2 < 0 || b1 < 0 || b2 < 0) return fallback;
    BshColor c;
    c.r = r1 * 16 + r2;
    c.g = g1 * 16 + g2;
    c.b = b1 * 16 + b2;
    return c;
}

static BshColor mix_color(BshColor a, BshColor b, double t) {
    BshColor c;
    c.r = (int)((double)a.r + ((double)b.r - (double)a.r) * t + 0.5);
    c.g = (int)((double)a.g + ((double)b.g - (double)a.g) * t + 0.5);
    c.b = (int)((double)a.b + ((double)b.b - (double)a.b) * t + 0.5);
    return c;
}

static void parse_font_name(const char *font, char *family, size_t fam_cap, int *size) {
    const char *src = (font != NULL && font[0] != '\0') ? font : "OpenMono 13";
    *size = 13;
    strncpy(family, src, fam_cap - 1u);
    family[fam_cap - 1u] = '\0';
    const char *sp = strrchr(src, ' ');
    if (sp != NULL && sp[1] != '\0') {
        int digits = 1;
        for (const char *p = sp + 1; *p != '\0'; p++) {
            if (*p < '0' || *p > '9') { digits = 0; break; }
        }
        if (digits) {
            int sz = atoi(sp + 1);
            if (sz >= 8 && sz <= 72) {
                *size = sz;
                size_t n = (size_t)(sp - src);
                if (n >= fam_cap) n = fam_cap - 1u;
                memcpy(family, src, n);
                family[n] = '\0';
            }
        }
    }
}

static void set_label_bytes(GtkWidget *label, const unsigned char *s, size_t len) {
    if (label == NULL) return;
    char *t = dup_slice(s, len);
    const char *cur = gtk_label_get_text(GTK_LABEL(label));
    if (t != NULL && strcmp(cur != NULL ? cur : "", t) != 0) gtk_label_set_text(GTK_LABEL(label), t);
    free(t);
}

static void set_calendar_date_label(Bshell *b, const unsigned char *s, size_t len) {
    if (b == NULL || b->cal_date_label == NULL) return;
    char *raw = dup_slice(s, len);
    if (raw == NULL) raw = strdup("");
    if (b->cal_date_source != NULL && strcmp(b->cal_date_source, raw) == 0) { free(raw); return; }
    free(b->cal_date_source);
    b->cal_date_source = strdup(raw);
    char *comma = strchr(raw, ',');
    if (comma == NULL) {
        gtk_label_set_text(GTK_LABEL(b->cal_date_label), raw);
        free(raw);
        return;
    }
    char *weekday = strndup(raw, (size_t)(comma - raw));
    char *rest = comma + 1;
    while (*rest == ' ') rest++;
    for (char *q = weekday; *q != '\0'; q++) {
        if (*q >= 'a' && *q <= 'z') *q = (char)(*q - 'a' + 'A');
    }
    char *rest_upper = strdup(rest);
    for (char *q = rest_upper; *q != '\0'; q++) {
        if (*q >= 'a' && *q <= 'z') *q = (char)(*q - 'a' + 'A');
    }
    char *ew = g_markup_escape_text(weekday, -1);
    char *er = g_markup_escape_text(rest_upper, -1);
    char *markup = g_strdup_printf("<span font_desc=\"OpenMono 10\" weight=\"bold\" foreground=\"#%02x%02x%02x\">%s</span>\n<span font_desc=\"Anton 22\" foreground=\"#%02x%02x%02x\">%s</span>",
        b->accent.r, b->accent.g, b->accent.b, ew, b->fg.r, b->fg.g, b->fg.b, er);
    gtk_label_set_markup(GTK_LABEL(b->cal_date_label), markup);
    g_free(markup); g_free(ew); g_free(er); free(weekday); free(rest_upper); free(raw);
}

static char *label_get_text(GtkWidget *label) {
    if (label == NULL) return strdup("");
    const char *t = gtk_label_get_text(GTK_LABEL(label));
    return strdup(t != NULL ? t : "");
}

static void set_class_flag(GtkWidget *w, const char *cls, int on) {
    if (w == NULL) return;
    gboolean has = gtk_widget_has_css_class(w, cls);
    if (on && !has) gtk_widget_add_css_class(w, cls);
    else if (!on && has) gtk_widget_remove_css_class(w, cls);
}

static void set_pointer_cursor(GtkWidget *w) {
    if (w != NULL) gtk_widget_set_cursor_from_name(w, "pointer");
}

static void push_event(Bshell *b, int action, int value) {
    if (b == NULL || action == EV_NONE) return;
    if (b->event_count >= 64) return;
    int idx = (b->event_head + b->event_count) % 64;
    b->events[idx] = action * 1000 + value;
    b->event_count++;
}

static void attach_action(GtkWidget *w, Bshell *b, int action, int value) {
    if (w == NULL) return;
    g_object_set_data(G_OBJECT(w), "bshell", b);
    g_object_set_data(G_OBJECT(w), "action", GINT_TO_POINTER(action));
    g_object_set_data(G_OBJECT(w), "value", GINT_TO_POINTER(value));
}

static void on_button_action(GtkButton *btn, gpointer user_data) {
    (void)user_data;
    Bshell *b = (Bshell *)g_object_get_data(G_OBJECT(btn), "bshell");
    int action = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(btn), "action"));
    int value = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(btn), "value"));
    if (b != NULL) {
        if (action == EV_WORKSPACE && value >= 1 && value <= 10) {
            b->ws_active = value;
            b->ws_optimistic_until = g_get_monotonic_time() + 300000;
            g_atomic_int_set(&b->hypr_active_new, 0);
            apply_workspace_state(b);
        }
        push_event(b, action, value);
    }
}

static GtkWidget *make_icon_button(const char *icon, const char *cls, Bshell *b, int action, int value) {
    GtkWidget *btn = gtk_button_new();
    GtkWidget *lab = gtk_label_new(icon);
    gtk_widget_add_css_class(lab, "icon");
    gtk_button_set_child(GTK_BUTTON(btn), lab);
    if (cls != NULL) gtk_widget_add_css_class(btn, cls);
    attach_action(btn, b, action, value);
    g_signal_connect(btn, "clicked", G_CALLBACK(on_button_action), NULL);
    set_pointer_cursor(btn);
    return btn;
}

static void add_css_provider(Bshell *b);

static void append_base_font_css(GString *css, const char *family, int font_size, BshColor fg) {
    g_string_append_printf(css, "window, .card, .bar, .row, .popup-root { font-family: \"%s\"; font-size: %dpx; color: #%02x%02x%02x; }\n",
        family != NULL && family[0] != '\0' ? family : "OpenMono", font_size, fg.r, fg.g, fg.b);
}

static void build_css(Bshell *b) {
    int dark = ((b->bg.r * 299 + b->bg.g * 587 + b->bg.b * 114) < 128000);
    int pill_r = dark ? 255 : 0;
    int pill_g = dark ? 255 : 0;
    int pill_b = dark ? 255 : 0;
    GString *css = g_string_new("");
    g_string_append(css, "window { background-color: transparent; }\n");
    g_string_append(css, ".popup-bg { background-color: transparent; }\n");
    {
        BshColor veil = mix_color(b->bg, (BshColor){ 0, 0, 0 }, 0.35);
        g_string_append_printf(css, ".session-bg { background-color: rgba(%d,%d,%d,0.56); }\n", veil.r, veil.g, veil.b);
    }
    g_string_append_printf(css, "tooltip, tooltip.background { background-color: rgba(%d,%d,%d,0.94); border: 1px solid rgba(%d,%d,%d,0.55); border-radius: 6px; padding: 4px 7px; box-shadow: none; }\n",
        b->bg.r, b->bg.g, b->bg.b, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, "tooltip label { color: #%02x%02x%02x; font-family: \"OpenMono\"; font-size: 11px; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".card-shell { border-radius: 12px; box-shadow: 0 16px 44px rgba(0,0,0,0.50), 0 0 28px rgba(%d,%d,%d,0.16); }\n",
        b->accent.r, b->accent.g, b->accent.b);
    g_string_append(css, ".bar { background: none; border: none; box-shadow: none; padding-left: 16px; padding-right: 16px; }\n");
    append_base_font_css(css, b->font_family, b->font_size, b->fg);
    g_string_append_printf(css, "button { background: none; border: none; box-shadow: none; outline: none; padding: 0; margin: 0; min-height: 0; min-width: 0; color: #%02x%02x%02x; }\n",
        b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, "button:hover { background-color: rgba(%d,%d,%d,0.20); border-radius: 3px; }\n",
        b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".slash { font-family: \"Anton\"; font-size: 17px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".place-kicker { font-family: \"Anton\"; font-size: 12px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".place-title { font-family: \"Anton\"; font-size: 40px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".place-sub { font-family: \"OpenMono Kinky\"; font-size: 13px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".place-key { background-color: rgba(%d,%d,%d,0.14); border: 1px solid rgba(%d,%d,%d,0.34); border-radius: 5px; padding: 3px 7px; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".place-key-text { font-family: \"OpenMono\"; font-size: 10px; font-weight: 700; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".place-hint { font-family: \"OpenMono\"; font-size: 10px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".place-meta { font-family: \"OpenMono\"; font-size: 10px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".submap { background-color: #%02x%02x%02x; color: #%02x%02x%02x; border-radius: 2px; padding: 2px 8px; font-family: \"Anton\"; font-size: 13px; }\n",
        b->fg.r, b->fg.g, b->fg.b, b->bg.r, b->bg.g, b->bg.b);
    g_string_append_printf(css, ".battery { color: #%02x%02x%02x; font-size: 11px; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append(css, ".icon { font-family: \"OpenMono Nerd\"; font-size: 15px; }\n");
    g_string_append_printf(css, ".right-cluster { background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.38); border-radius: 9px; }\n",
        b->bg.r, b->bg.g, b->bg.b, dark ? 0.34 : 0.40, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, ".clock { padding: 0 11px; min-height: 28px; border: none; border-radius: 6px; background: transparent; }\n");
    g_string_append_printf(css, ".clock-date { font-size: 10px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".clock-slash { font-family: \"Anton\"; font-size: 12px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".clock-time { font-family: \"Anton\"; font-size: 18px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".clock:hover { background-color: rgba(%d,%d,%d,0.16); }\n",
        b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".clock.active { background-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".on-accent { color: #%02x%02x%02x; }\n", b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append(css, ".card { padding: 18px; background: transparent; border: none; box-shadow: none; }\n");
    g_string_append_printf(css, ".muted { color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".small { font-size: 11px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".tiny { font-size: 9px; color: #%02x%02x%02x; font-weight: 700; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".fact-value { font-size: 13px; font-weight: 700; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append(css, ".kinky { font-family: \"OpenMono Kinky\"; }\n");
    g_string_append(css, ".mono { font-family: \"OpenMono\"; }\n");
    g_string_append(css, ".bold { font-weight: 700; }\n");
    g_string_append_printf(css, ".cal-date { color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".weather-box { background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.24); border-left: 2px solid #%02x%02x%02x; border-radius: 7px; padding: 11px 12px; }\n",
        b->surface.r, b->surface.g, b->surface.b, dark ? 0.30 : 0.38, b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".weather-icon { font-family: \"OpenMono Nerd\"; font-size: 36px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".weather-temp { font-family: \"Anton\"; font-size: 32px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".weather-desc { font-family: \"OpenMono Kinky\"; font-size: 12px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".weather-hl { font-size: 10px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".cal-month { font-family: \"Anton\"; font-size: 18px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".cal-nav { min-width: 28px; min-height: 28px; border-radius: 6px; border: 1px solid rgba(%d,%d,%d,0.36); background-color: rgba(%d,%d,%d,%.3f); font-family: \"OpenMono\"; font-size: 18px; color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->surface.r, b->surface.g, b->surface.b, dark ? 0.32 : 0.38, b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".cal-nav:hover { background-color: #%02x%02x%02x; color: #%02x%02x%02x; border-color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".cal-head { font-size: 10px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".cal-day { min-width: 44px; min-height: 36px; font-size: 13px; font-weight: 600; color: #%02x%02x%02x; border-radius: 4px; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".cal-weekend { color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".cal-today { background-color: #%02x%02x%02x; color: #%02x%02x%02x; border-radius: 5px; font-family: \"Anton\"; font-size: 16px; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".icon-btn { min-width: 30px; min-height: 30px; border-radius: 6px; border: 1px solid rgba(%d,%d,%d,0.36); background-color: rgba(%d,%d,%d,%.3f); color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->surface.r, b->surface.g, b->surface.b, dark ? 0.32 : 0.38, b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".icon-btn:hover { background-color: #%02x%02x%02x; color: #%02x%02x%02x; border-color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".tile { min-height: 78px; padding: 10px; border: 1px solid rgba(%d,%d,%d,0.32); border-radius: 7px; background-color: rgba(%d,%d,%d,%.3f); color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->surface.r, b->surface.g, b->surface.b, dark ? 0.30 : 0.38, b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".tile:hover { border-color: #%02x%02x%02x; background-color: rgba(%d,%d,%d,0.12); }\n", b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".tile.tile-on { border-color: #%02x%02x%02x; background-color: rgba(%d,%d,%d,0.14); }\n", b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".tile.tile-alert { border-color: #%02x%02x%02x; background-color: rgba(%d,%d,%d,0.12); }\n", b->alert.r, b->alert.g, b->alert.b, b->alert.r, b->alert.g, b->alert.b);
    g_string_append_printf(css, ".tile-title { font-size: 9px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".tile-value { font-size: 12px; font-weight: 600; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".vol-value { font-family: \"Anton\"; font-size: 26px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".vol-icon { font-family: \"OpenMono Nerd\"; font-size: 20px; min-width: 22px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".tile.ts-tile { min-height: 0; padding: 11px 12px; }\n");
    g_string_append_printf(css, ".status-dot { min-width: 8px; min-height: 8px; border-radius: 999px; background-color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".status-dot.dot-up { background-color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".status-dot.dot-warn { background-color: #%02x%02x%02x; }\n", b->alert.r, b->alert.g, b->alert.b);
    g_string_append_printf(css, ".status-dot.dot-muted { background-color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".media-kicker { font-family: \"Anton\"; font-size: 10px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-art { border-radius: 3px; }\n");
    g_string_append_printf(css, ".alert-icon { color: #%02x%02x%02x; }\n", b->alert.r, b->alert.g, b->alert.b);
    g_string_append_printf(css, ".row { background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.30); border-left: 2px solid rgba(%d,%d,%d,0.72); border-radius: 6px; padding: 9px 11px; }\n",
        b->surface.r, b->surface.g, b->surface.b, dark ? 0.26 : 0.34, b->border.r, b->border.g, b->border.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".row-icon-wrap { background-color: rgba(%d,%d,%d,0.12); border: 1px solid rgba(%d,%d,%d,0.32); border-radius: 3px; min-width: 34px; min-height: 34px; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".row-title { font-size: 9px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".row-value { font-size: 14px; font-weight: 600; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".row-icon { font-family: \"OpenMono Nerd\"; font-size: 17px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".row-icon-big { font-family: \"OpenMono Nerd\"; font-size: 19px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append(css, ".dot { font-family: \"OpenMono Nerd\"; font-size: 12px; }\n");
    g_string_append_printf(css, ".dot-up { color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".dot-warn { color: #%02x%02x%02x; }\n", b->alert.r, b->alert.g, b->alert.b);
    g_string_append_printf(css, ".dot-muted { color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".separator { background-color: rgba(%d,%d,%d,0.55); min-height: 1px; }\n", b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, ".ctl-header { font-family: \"Anton\"; font-size: 18px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".media-title { font-weight: 700; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".media-artist { font-family: \"OpenMono Kinky\"; font-size: 12px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".media-icon-wrap { background-color: rgba(%d,%d,%d,0.12); border: 1px solid rgba(%d,%d,%d,0.32); border-radius: 3px; min-width: 44px; min-height: 44px; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-icon { font-family: \"OpenMono Nerd\"; font-size: 21px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-btn { min-width: 28px; min-height: 28px; border-radius: 6px; border: 1px solid rgba(%d,%d,%d,0.38); background-color: rgba(%d,%d,%d,0.30); color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->surface.r, b->surface.g, b->surface.b, b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".media-play-btn { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-play { color: #%02x%02x%02x; font-size: 19px; }\n", b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append(css, ".media-ctrl { font-size: 17px; }\n");
    g_string_append_printf(css, ".media-btn:hover { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, "switch { background-color: rgba(%d,%d,%d,%.3f); border-radius: 999px; min-width: 34px; min-height: 18px; border: 1px solid rgba(%d,%d,%d,0.50); }\n",
        b->bg.r, b->bg.g, b->bg.b, dark ? 0.8 : 0.5, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, "switch:checked { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, "switch slider { min-width: 12px; min-height: 12px; border-radius: 999px; background-color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, "switch:checked slider { background-color: #%02x%02x%02x; }\n", b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append(css, "scale { min-height: 20px; }\n");
    g_string_append_printf(css, "scale trough { background-color: rgba(%d,%d,%d,0.75); min-height: 4px; border-radius: 999px; border: 1px solid rgba(%d,%d,%d,0.30); }\n",
        b->bg.r, b->bg.g, b->bg.b, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, "scale highlight { background-color: #%02x%02x%02x; min-height: 4px; border-radius: 999px; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, "scale slider { border-radius: 999px; background-color: #%02x%02x%02x; border: 2px solid #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->bg.r, b->bg.g, b->bg.b);
    g_string_append_printf(css, ".deck-header { font-family: \"Anton\"; font-size: 20px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".deck-close { min-width: 28px; min-height: 28px; border-radius: 6px; border: 1px solid rgba(%d,%d,%d,0.42); font-family: \"OpenMono\"; font-size: 17px; color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".deck-close:hover { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".tabs { background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.34); border-radius: 9px; padding: 3px; }\n",
        b->surface.r, b->surface.g, b->surface.b, dark ? 0.28 : 0.36, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, ".tab { min-height: 28px; padding: 4px 8px; border-radius: 6px; font-family: \"Anton\"; font-size: 13px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".tab:hover { background-color: rgba(%d,%d,%d,0.18); color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".tab.tab-active { background-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".tab.tab-active:hover { background-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".mini-stat { background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.30); border-radius: 6px; padding: 8px 10px; }\n",
        b->surface.r, b->surface.g, b->surface.b, dark ? 0.28 : 0.36, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, ".mini-label { font-size: 9px; font-weight: 700; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".mini-value { font-family: \"Anton\"; font-size: 18px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".media-big-icon { font-family: \"OpenMono Nerd\"; font-size: 64px; color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-art-big { border-radius: 8px; border: 1px solid rgba(%d,%d,%d,0.50); background-color: rgba(%d,%d,%d,0.50); box-shadow: 0 6px 18px rgba(0,0,0,0.35), 0 0 14px rgba(%d,%d,%d,0.18); }\n",
        b->border.r, b->border.g, b->border.b, b->bg.r, b->bg.g, b->bg.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-title-big { font-family: \"Anton\"; font-size: 21px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".media-artist-big { font-family: \"OpenMono Kinky\"; font-size: 13px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, "progressbar.media-progress { min-height: 6px; }\n");
    g_string_append_printf(css, ".media-progress trough { background-color: rgba(%d,%d,%d,0.75); min-height: 5px; border-radius: 999px; border: 1px solid rgba(%d,%d,%d,0.30); }\n",
        b->bg.r, b->bg.g, b->bg.b, b->border.r, b->border.g, b->border.b);
    g_string_append_printf(css, ".media-progress progress { background-color: #%02x%02x%02x; min-height: 5px; border-radius: 999px; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-time { font-family: \"OpenMono\"; font-size: 11px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".media-btn-big { min-width: 44px; min-height: 44px; border-radius: 7px; border: 1px solid rgba(%d,%d,%d,0.42); background-color: rgba(%d,%d,%d,0.32); color: #%02x%02x%02x; }\n",
        b->border.r, b->border.g, b->border.b, b->surface.r, b->surface.g, b->surface.b, b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".media-play-big { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".media-play-icon { font-size: 25px; color: #%02x%02x%02x; }\n", b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append(css, ".media-ctrl-big { font-size: 21px; }\n");
    g_string_append_printf(css, ".media-btn-big:hover { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".clock-time.feedback { color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".clock-date.feedback { color: #%02x%02x%02x; }\n", b->accent.r, b->accent.g, b->accent.b);
    g_string_append_printf(css, ".sess-title { font-family: \"Anton\"; font-size: 24px; color: #%02x%02x%02x; }\n", b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".sess-sub { font-family: \"OpenMono Kinky\"; font-size: 12px; color: #%02x%02x%02x; }\n", b->muted.r, b->muted.g, b->muted.b);
    g_string_append_printf(css, ".sess { min-width: 94px; min-height: 100px; border-top-left-radius: 47px; border-top-right-radius: 47px; border-bottom-left-radius: 6px; border-bottom-right-radius: 6px; background-color: rgba(%d,%d,%d,%.3f); border: 1px solid rgba(%d,%d,%d,0.50); color: #%02x%02x%02x; }\n",
        b->bg.r, b->bg.g, b->bg.b, dark ? 0.6 : 0.35, b->border.r, b->border.g, b->border.b, b->fg.r, b->fg.g, b->fg.b);
    g_string_append_printf(css, ".sess:hover { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; color: #%02x%02x%02x; }\n",
        b->accent.r, b->accent.g, b->accent.b, b->accent.r, b->accent.g, b->accent.b, b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    g_string_append_printf(css, ".sess.armed { background-color: #%02x%02x%02x; border-color: #%02x%02x%02x; color: #ffffff; }\n",
        b->alert.r, b->alert.g, b->alert.b, b->alert.r, b->alert.g, b->alert.b);
    g_string_append_printf(css, ".sess.armed:hover { background-color: #%02x%02x%02x; }\n", b->alert.r, b->alert.g, b->alert.b);
    g_string_append(css, ".sess-icon { font-family: \"OpenMono Nerd\"; font-size: 30px; color: inherit; }\n");
    g_string_append(css, ".sess-label { font-size: 12px; font-weight: 700; color: inherit; }\n");
    g_string_append_printf(css, ".alert-icon { color: #%02x%02x%02x; }\n", b->alert.r, b->alert.g, b->alert.b);
    gtk_css_provider_load_from_string(b->css, css->str);
    g_string_free(css, TRUE);
}

static void add_css_provider(Bshell *b) {
    if (b->css == NULL) {
        b->css = gtk_css_provider_new();
        GdkDisplay *display = gdk_display_get_default();
        if (display != NULL) {
            gtk_style_context_add_provider_for_display(display, GTK_STYLE_PROVIDER(b->css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
    }
    build_css(b);
}

static void draw_text(cairo_t *cr, const char *text, const char *font, double x, double y, double r, double g, double b) {
    if (text == NULL || text[0] == '\0') return;
    PangoLayout *layout = pango_cairo_create_layout(cr);
    PangoFontDescription *desc = pango_font_description_from_string(font);
    pango_layout_set_font_description(layout, desc);
    pango_layout_set_text(layout, text, -1);
    pango_font_description_free(desc);
    cairo_set_source_rgb(cr, r, g, b);
    cairo_move_to(cr, x, y);
    pango_cairo_show_layout(cr, layout);
    g_object_unref(layout);
}

static void rounded_rect(cairo_t *cr, double x, double y, double w, double h, double r) {
    if (r > w / 2.0) r = w / 2.0;
    if (r > h / 2.0) r = h / 2.0;
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - r, y + r, r, -G_PI / 2.0, 0.0);
    cairo_arc(cr, x + w - r, y + h - r, r, 0.0, G_PI / 2.0);
    cairo_arc(cr, x + r, y + h - r, r, G_PI / 2.0, G_PI);
    cairo_arc(cr, x + r, y + r, r, G_PI, 3.0 * G_PI / 2.0);
    cairo_close_path(cr);
}

static void bsh_grain(cairo_t *cr, double x, double y, double w, double h, unsigned int seed, int count, double alpha) {
    unsigned int s = seed != 0u ? seed : 1u;
    for (int i = 0; i < count; i++) {
        s = s * 1664525u + 1013904223u;
        double px = x + ((double)(s % 10000u) / 10000.0) * w;
        s = s * 1664525u + 1013904223u;
        double py = y + ((double)(s % 10000u) / 10000.0) * h;
        s = s * 1664525u + 1013904223u;
        double shade = (double)(s % 1000u) / 1000.0;
        cairo_set_source_rgba(cr, shade, shade, shade, alpha);
        cairo_rectangle(cr, px, py, 1.0, 1.0);
        cairo_fill(cr);
    }
}

static int bsh_is_dark(Bshell *b) {
    return ((b->bg.r * 299 + b->bg.g * 587 + b->bg.b * 114) < 128000);
}

static void bsh_glint(Bshell *b, cairo_t *cr, double x, double y, double w, double h, double t, double base) {
    double on = b->attune_on ? 1.0 : 0.35;
    BshColor hi = mix_color(b->accent, b->fg, 0.28);
    for (int k = 0; k < 2; k++) {
        double phase = t * (0.045 + 0.018 * k) + b->seed * (0.011 + 0.013 * k);
        double cx = x + w * (0.5 + 0.34 * sin(phase + k * 2.3));
        double cy = y + h * (0.52 + 0.16 * cos(phase * 0.8 + k * 1.7));
        double rad = h * (1.7 + 0.5 * k) + w * 0.16;
        cairo_pattern_t *rg = cairo_pattern_create_radial(cx, cy, 0.0, cx, cy, rad);
        double a = base * (0.7 + b->pulse * 0.9 + b->energy * 0.35) * on * (k == 0 ? 1.0 : 0.6);
        cairo_pattern_add_color_stop_rgba(rg, 0.0, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, a);
        cairo_pattern_add_color_stop_rgba(rg, 0.5, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, a * 0.45);
        cairo_pattern_add_color_stop_rgba(rg, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
        cairo_set_source(cr, rg);
        cairo_paint(cr);
        cairo_pattern_destroy(rg);
    }
}

static void bsh_ribbon(Bshell *b, cairo_t *cr, double x, double y, double w, double h, double t, int which, double alpha) {
    double on = b->attune_on ? 1.0 : 0.35;
    double amp = h * (0.20 + 0.14 * b->pulse);
    int steps = 96;
    cairo_new_path(cr);
    for (int i = 0; i <= steps; i++) {
        double u = (double)i / (double)steps;
        double px = x + u * w;
        double ph = u * 5.2 + t * (0.10 + 0.05 * b->pulse) + b->seed * 0.02 + which * 2.7;
        double py = y + h * 0.52
            + sin(ph) * amp * (0.6 + 0.35 * sin(u * 3.1 - t * 0.06 + which))
            + sin(ph * 1.9 + 1.3) * h * 0.05;
        if (i == 0) cairo_move_to(cr, px, py);
        else cairo_line_to(cr, px, py);
    }
    cairo_set_line_width(cr, 1.0);
    cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, alpha * on);
    cairo_stroke(cr);
}

static void bsh_apply_bar_vis(Bshell *b) {
    if (b == NULL) return;
    if (b->bar_content != NULL) gtk_widget_set_opacity(b->bar_content, b->posture_vis);
    if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
}

static double bsh_vis_target(Bshell *b) {
    if (b == NULL) return 1.0;
    if (b->posture == 1 && !b->bar_hover) return 0.45;
    return 1.0;
}

static gboolean bsh_vis_tick(gpointer data) {
    Bshell *b = (Bshell *)data;
    if (b == NULL || b->closed) return G_SOURCE_REMOVE;
    double target = bsh_vis_target(b);
    double step = 0.22;
    if (b->posture_vis < target) {
        b->posture_vis += step;
        if (b->posture_vis >= target - 0.002) b->posture_vis = target;
    } else if (b->posture_vis > target) {
        b->posture_vis -= step;
        if (b->posture_vis <= target + 0.002) b->posture_vis = target;
    }
    bsh_apply_bar_vis(b);
    if (fabs(b->posture_vis - target) < 0.001) {
        b->vis_timer = 0;
        return G_SOURCE_REMOVE;
    }
    return G_SOURCE_CONTINUE;
}

static void bsh_update_posture_visibility(Bshell *b) {
    if (b == NULL) return;
    double target = bsh_vis_target(b);
    if (b->reduced) {
        if (b->vis_timer != 0) { g_source_remove(b->vis_timer); b->vis_timer = 0; }
        b->posture_vis = target;
        bsh_apply_bar_vis(b);
        return;
    }
    if (fabs(target - b->posture_vis) < 0.002) {
        b->posture_vis = target;
        bsh_apply_bar_vis(b);
        return;
    }
    if (b->vis_timer == 0) b->vis_timer = g_timeout_add(33u, bsh_vis_tick, b);
}

static void draw_sky_arc_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    double w = (double)width;
    double h = (double)height;
    double cx = w * 0.5;
    double cy = h - 4.0;
    double r = w * 0.5 - 5.0;
    if (r < 4.0) return;
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_source_rgba(cr, b->border.r / 255.0, b->border.g / 255.0, b->border.b / 255.0, 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 1.5, cy);
    cairo_line_to(cr, w - 1.5, cy);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, b->border.r / 255.0, b->border.g / 255.0, b->border.b / 255.0, 0.70);
    cairo_set_line_width(cr, 1.2);
    cairo_arc(cr, cx, cy, r, BSH_PI, 2.0 * BSH_PI);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, b->muted.r / 255.0, b->muted.g / 255.0, b->muted.b / 255.0, 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, cx - r, cy - 2.0);
    cairo_line_to(cr, cx - r, cy + 2.0);
    cairo_stroke(cr);
    cairo_move_to(cr, cx + r, cy - 2.0);
    cairo_line_to(cr, cx + r, cy + 2.0);
    cairo_stroke(cr);
    double e = b->sky_elevation;
    if (!isfinite(e)) e = 0.0;
    if (e < -18.0) e = -18.0;
    if (e > 18.0) e = 18.0;
    double p = (e + 18.0) / 36.0;
    double ang = BSH_PI + p * BSH_PI;
    double sx = cx + r * cos(ang);
    double sy = cy + r * sin(ang);
    int day = e >= -6.0;
    BshColor accent_text = mix_color(b->accent, b->fg, 0.30);
    BshColor sun = day ? mix_color(accent_text, b->accent, 0.35)
                       : mix_color(accent_text, b->fg, 0.22);
    cairo_pattern_t *rg = cairo_pattern_create_radial(sx, sy, 0.0, sx, sy, 9.0);
    cairo_pattern_add_color_stop_rgba(rg, 0.0, sun.r / 255.0, sun.g / 255.0, sun.b / 255.0, 0.50);
    cairo_pattern_add_color_stop_rgba(rg, 1.0, sun.r / 255.0, sun.g / 255.0, sun.b / 255.0, 0.0);
    cairo_set_source(cr, rg);
    cairo_arc(cr, sx, sy, 9.0, 0.0, 2.0 * BSH_PI);
    cairo_fill(cr);
    cairo_pattern_destroy(rg);
    cairo_set_source_rgba(cr, sun.r / 255.0, sun.g / 255.0, sun.b / 255.0, 0.98);
    cairo_arc(cr, sx, sy, 3.1, 0.0, 2.0 * BSH_PI);
    cairo_fill(cr);
    if (!day) {
        cairo_set_source_rgba(cr, b->surface.r / 255.0, b->surface.g / 255.0, b->surface.b / 255.0, 0.96);
        cairo_arc(cr, sx + 1.7, sy - 1.2, 2.6, 0.0, 2.0 * BSH_PI);
        cairo_fill(cr);
    }
}

#define WS_W 26.0
#define WS_H 25.0
#define WS_GAP 4.0
#define WS_CANVAS_H 29.0
#define WS_BLOB_H 27.0
#define WS_BLOB_W 27.5

static void draw_centered_label(cairo_t *cr, const char *text, const char *font, double cx, double cy, BshColor col) {
    if (text == NULL || text[0] == '\0') return;
    PangoLayout *layout = pango_cairo_create_layout(cr);
    PangoFontDescription *desc = pango_font_description_from_string(font);
    pango_layout_set_font_description(layout, desc);
    pango_layout_set_text(layout, text, -1);
    PangoRectangle ink;
    pango_layout_get_pixel_extents(layout, &ink, NULL);
    cairo_set_source_rgb(cr, col.r / 255.0, col.g / 255.0, col.b / 255.0);
    cairo_move_to(cr, cx - (ink.x + ink.width * 0.5), cy - (ink.y + ink.height * 0.5));
    pango_cairo_show_layout(cr, layout);
    pango_font_description_free(desc);
    g_object_unref(layout);
}

static int ws_target_geometry(Bshell *b, double *cx_out, double *w_out) {
    int pos = 0;
    for (int id = 1; id <= 10; id++) {
        if (!b->ws_visible[id]) continue;
        if (id == b->ws_active) {
            *cx_out = (double)pos * (WS_W + WS_GAP) + WS_W * 0.5;
            *w_out = WS_BLOB_W;
            return 1;
        }
        pos++;
    }
    return 0;
}

static int ws_id_at_x(Bshell *b, double x) {
    int pos = 0;
    for (int id = 1; id <= 10; id++) {
        if (!b->ws_visible[id]) continue;
        double left = (double)pos * (WS_W + WS_GAP);
        if (x >= left && x <= left + WS_W) return id;
        pos++;
    }
    return 0;
}

static void ws_jelly_path(cairo_t *cr, double cx, double cy, double rx, double ry, double wob, double phase) {
    const int n = 72;
    cairo_new_path(cr);
    for (int i = 0; i <= n; i++) {
        double t = (double)i * (2.0 * BSH_PI / (double)n);
        double ct = cos(t);
        double st = sin(t);
        double sx = ct >= 0.0 ? 1.0 : -1.0;
        double sy = st >= 0.0 ? 1.0 : -1.0;
        double px = rx * sx * pow(fabs(ct), 0.62);
        double py = ry * sy * pow(fabs(st), 0.62);
        if (wob > 0.001) {
            double mod = 1.0 + wob * (0.045 * sin(3.0 * t + phase) + 0.025 * sin(2.0 * t - phase * 1.4));
            px *= mod;
            py *= mod;
        }
        if (i == 0) cairo_move_to(cr, cx + px, cy + py);
        else cairo_line_to(cr, cx + px, cy + py);
    }
    cairo_close_path(cr);
}

static gboolean ws_anim_tick_cb(gpointer data) {
    Bshell *b = (Bshell *)data;
    if (b == NULL || b->closed) {
        if (b != NULL) b->ws_anim_timer = 0;
        return G_SOURCE_REMOVE;
    }
    if (b->reduced) {
        b->ws_blob_cx = b->ws_blob_target_cx;
        b->ws_blob_w = b->ws_blob_target_w;
        b->ws_blob_vel_c = 0.0;
        b->ws_blob_vel_w = 0.0;
        b->ws_blob_wobble = 0.0;
        b->ws_anim_timer = 0;
        if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
        return G_SOURCE_REMOVE;
    }
    const double dt = 1.0 / 60.0;
    double dc = b->ws_blob_target_cx - b->ws_blob_cx;
    double stretch = fabs(dc) * 0.85;
    if (stretch > 40.0) stretch = 40.0;
    double target_w = b->ws_blob_target_w + stretch;
    b->ws_blob_vel_c += dc * 175.0 * dt;
    b->ws_blob_vel_c *= exp(-16.0 * dt);
    b->ws_blob_cx += b->ws_blob_vel_c * dt;
    double dw = target_w - b->ws_blob_w;
    b->ws_blob_vel_w += dw * 210.0 * dt;
    b->ws_blob_vel_w *= exp(-12.5 * dt);
    b->ws_blob_w += b->ws_blob_vel_w * dt;
    if (b->ws_blob_w < 14.0) b->ws_blob_w = 14.0;
    b->ws_blob_wobble *= exp(-3.4 * dt);
    b->ws_blob_phase += dt * 15.0;
    if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
    if (fabs(dc) < 0.08 && fabs(b->ws_blob_vel_c) < 0.5 && fabs(target_w - b->ws_blob_w) < 0.08 && fabs(b->ws_blob_vel_w) < 0.6 && b->ws_blob_wobble < 0.03) {
        b->ws_blob_cx = b->ws_blob_target_cx;
        b->ws_blob_w = b->ws_blob_target_w;
        b->ws_blob_vel_c = 0.0;
        b->ws_blob_vel_w = 0.0;
        b->ws_blob_wobble = 0.0;
        b->ws_anim_timer = 0;
        if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
        return G_SOURCE_REMOVE;
    }
    return G_SOURCE_CONTINUE;
}

static void ws_sync_target(Bshell *b, int snap) {
    if (b == NULL) return;
    double tc = 0.0;
    double tw = 0.0;
    if (!ws_target_geometry(b, &tc, &tw)) return;
    if (snap || b->reduced || !b->ws_has_blob) {
        b->ws_blob_cx = tc;
        b->ws_blob_w = tw;
        b->ws_blob_target_cx = tc;
        b->ws_blob_target_w = tw;
        b->ws_blob_vel_c = 0.0;
        b->ws_blob_vel_w = 0.0;
        b->ws_blob_wobble = 0.0;
        b->ws_has_blob = 1;
        if (b->ws_anim_timer != 0) { g_source_remove(b->ws_anim_timer); b->ws_anim_timer = 0; }
        if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
        return;
    }
    if (fabs(tc - b->ws_blob_target_cx) < 0.01 && fabs(tw - b->ws_blob_target_w) < 0.01) return;
    b->ws_blob_target_cx = tc;
    b->ws_blob_target_w = tw;
    double wobble = 0.55 + fabs(tc - b->ws_blob_cx) / 120.0;
    if (wobble > 1.0) wobble = 1.0;
    if (wobble > b->ws_blob_wobble) b->ws_blob_wobble = wobble;
    if (b->ws_anim_timer == 0) b->ws_anim_timer = g_timeout_add(16u, ws_anim_tick_cb, b);
}

static void draw_ws_canvas_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    (void)width;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL) return;
    double cy = (double)height * 0.5;
    double chip_y = ((double)height - WS_H) * 0.5;
    int pos = 0;
    for (int id = 1; id <= 10; id++) {
        if (!b->ws_visible[id]) continue;
        double x = (double)pos * (WS_W + WS_GAP);
        pos++;
        if (id == b->ws_active) continue;
        int occupied = b->ws_mask[id - 1] == '1';
        int hover = b->ws_hover == id;
        rounded_rect(cr, x + 0.5, chip_y + 0.5, WS_W - 1.0, WS_H - 1.0, 6.0);
        if (hover) {
            cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.30);
            cairo_fill_preserve(cr);
            cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.90);
            cairo_set_line_width(cr, 1.0);
            cairo_stroke(cr);
        } else if (occupied) {
            cairo_set_source_rgba(cr, b->surface.r / 255.0, b->surface.g / 255.0, b->surface.b / 255.0, 0.38);
            cairo_fill_preserve(cr);
            cairo_set_source_rgba(cr, b->border.r / 255.0, b->border.g / 255.0, b->border.b / 255.0, 0.55);
            cairo_set_line_width(cr, 1.0);
            cairo_stroke(cr);
        } else {
            cairo_set_source_rgba(cr, b->border.r / 255.0, b->border.g / 255.0, b->border.b / 255.0, 0.28);
            cairo_set_line_width(cr, 1.0);
            cairo_stroke(cr);
        }
    }
    if (b->ws_has_blob) {
        double w = b->ws_blob_w;
        double ratio = WS_BLOB_W / (w > 1.0 ? w : WS_BLOB_W);
        double h = WS_BLOB_H * pow(ratio, 0.22);
        if (h > 28.6) h = 28.6;
        if (h < 23.0) h = 23.0;
        double cx = b->ws_blob_cx;
        double rx = w * 0.5;
        double ry = h * 0.5;
        double wob = b->ws_blob_wobble;
        double ph = b->ws_blob_phase;
        ws_jelly_path(cr, cx, cy + 1.2, rx + 1.6, ry + 1.2, wob * 0.7, ph);
        cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.16);
        cairo_fill(cr);
        ws_jelly_path(cr, cx, cy + 0.7, rx + 0.8, ry + 0.6, wob * 0.9, ph + 0.4);
        cairo_set_source_rgba(cr, b->bg.r / 255.0, b->bg.g / 255.0, b->bg.b / 255.0, 0.35);
        cairo_fill(cr);
        BshColor top = mix_color(b->accent, b->fg, 0.34);
        BshColor bot = mix_color(b->accent, b->bg, 0.16);
        ws_jelly_path(cr, cx, cy, rx, ry, wob, ph);
        cairo_pattern_t *pat = cairo_pattern_create_linear(cx - rx, cy - ry, cx + rx, cy + ry);
        cairo_pattern_add_color_stop_rgba(pat, 0.0, top.r / 255.0, top.g / 255.0, top.b / 255.0, 1.0);
        cairo_pattern_add_color_stop_rgba(pat, 0.48, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 1.0);
        cairo_pattern_add_color_stop_rgba(pat, 1.0, bot.r / 255.0, bot.g / 255.0, bot.b / 255.0, 1.0);
        cairo_set_source(cr, pat);
        cairo_fill(cr);
        cairo_pattern_destroy(pat);
        cairo_save(cr);
        ws_jelly_path(cr, cx, cy, rx, ry, wob, ph);
        cairo_clip(cr);
        cairo_save(cr);
        cairo_translate(cr, cx - rx * 0.08, cy - ry * 0.42);
        cairo_rotate(cr, -0.10);
        cairo_scale(cr, rx * 0.62, ry * 0.32);
        cairo_arc(cr, 0.0, 0.0, 1.0, 0.0, 2.0 * BSH_PI);
        cairo_restore(cr);
        cairo_pattern_t *gloss = cairo_pattern_create_linear(0.0, cy - ry * 0.78, 0.0, cy - ry * 0.05);
        cairo_pattern_add_color_stop_rgba(gloss, 0.0, 1.0, 1.0, 1.0, 0.46);
        cairo_pattern_add_color_stop_rgba(gloss, 0.55, 1.0, 1.0, 1.0, 0.16);
        cairo_pattern_add_color_stop_rgba(gloss, 1.0, 1.0, 1.0, 1.0, 0.02);
        cairo_set_source(cr, gloss);
        cairo_fill(cr);
        cairo_pattern_destroy(gloss);
        cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.55);
        cairo_arc(cr, cx - rx * 0.46, cy - ry * 0.42, ry * 0.11, 0.0, 2.0 * BSH_PI);
        cairo_fill(cr);
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.10);
        cairo_rectangle(cr, cx - rx * 1.2, cy + ry * 0.55, rx * 2.4, ry * 0.6);
        cairo_fill(cr);
        cairo_restore(cr);
        ws_jelly_path(cr, cx, cy, rx - 0.5, ry - 0.5, wob, ph);
        cairo_set_source_rgba(cr, 1.0, 1.0, 1.0, 0.18);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);
    }
    pos = 0;
    for (int id = 1; id <= 10; id++) {
        if (!b->ws_visible[id]) continue;
        double x = (double)pos * (WS_W + WS_GAP) + WS_W * 0.5;
        pos++;
        char num[4];
        snprintf(num, sizeof num, "%d", id);
        BshColor col = b->muted;
        if (id == b->ws_active) col = b->accent_fg;
        else if (b->ws_hover == id) col = b->fg;
        else if (b->ws_mask[id - 1] == '1') col = b->fg;
        draw_centered_label(cr, num, "Anton 15", x, cy, col);
    }
}

static void ws_update_hover(Bshell *b, double x) {
    int id = ws_id_at_x(b, x);
    if (id == b->ws_hover) return;
    b->ws_hover = id;
    if (id > 0 && b->ws_canvas != NULL) {
        char tip[40];
        snprintf(tip, sizeof tip, "Workspace %d", id);
        gtk_widget_set_tooltip_text(b->ws_canvas, tip);
    }
    if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
}

static void ws_on_motion(GtkEventControllerMotion *ctrl, double x, double y, gpointer data) {
    (void)ctrl;
    (void)y;
    Bshell *b = (Bshell *)data;
    if (b != NULL) ws_update_hover(b, x);
}

static void ws_on_leave(GtkEventControllerMotion *ctrl, gpointer data) {
    (void)ctrl;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    if (b->ws_hover != 0) {
        b->ws_hover = 0;
        if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
    }
}

static void ws_on_pressed(GtkGestureClick *gesture, int n_press, double x, double y, gpointer data) {
    (void)gesture;
    (void)n_press;
    (void)y;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    int id = ws_id_at_x(b, x);
    if (id < 1 || id > 10) return;
    b->ws_active = id;
    b->ws_optimistic_until = g_get_monotonic_time() + 300000;
    g_atomic_int_set(&b->hypr_active_new, 0);
    apply_workspace_state(b);
    push_event(b, EV_WORKSPACE, id);
}

static void draw_bar_bg_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    double w = (double)width;
    double h = (double)height;
    double t = b->seed * 1.9 + (double)b->energy * 3.0;
    int dark = bsh_is_dark(b);
    double vis = b->posture_vis;
    if (vis < 0.0) vis = 0.0;
    if (vis > 1.0) vis = 1.0;
    double dim = 0.30 + 0.70 * vis;
    BshColor top = mix_color(b->bg, b->surface, 0.62);
    BshColor bot = mix_color(b->bg, b->fg, 0.035);
    double a_top = (dark ? 0.66 : 0.72) * dim;
    double a_bot = (dark ? 0.54 : 0.62) * dim;
    cairo_pattern_t *pat = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(pat, 0.0, top.r / 255.0, top.g / 255.0, top.b / 255.0, a_top);
    cairo_pattern_add_color_stop_rgba(pat, 1.0, bot.r / 255.0, bot.g / 255.0, bot.b / 255.0, a_bot);
    cairo_set_source(cr, pat);
    cairo_rectangle(cr, 0.0, 0.0, w, h);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);
    cairo_save(cr);
    cairo_rectangle(cr, 0.0, 0.0, w, h);
    cairo_clip(cr);
    bsh_glint(b, cr, 0.0, 0.0, w, h, t, 0.055 * dim);
    bsh_ribbon(b, cr, 0.0, 0.0, w, h, t, 0, (0.10 + b->energy * 0.10) * dim);
    bsh_ribbon(b, cr, 0.0, 0.0, w, h, t, 1, (0.06 + b->pulse * 0.08) * dim);
    bsh_grain(cr, 0.0, 0.0, w, h, 421u, width * height / 160 + 120, (dark ? 0.05 : 0.036) * dim);
    cairo_set_source_rgba(cr, b->fg.r / 255.0, b->fg.g / 255.0, b->fg.b / 255.0, 0.09 * dim);
    cairo_rectangle(cr, 0.0, 0.5, w, 1.0);
    cairo_fill(cr);
    double on = (b->attune_on ? 1.0 : 0.4) * (0.35 + 0.65 * vis);
    cairo_pattern_t *glow = cairo_pattern_create_linear(0.0, h - 8.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(glow, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_pattern_add_color_stop_rgba(glow, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, (0.05 + b->energy * 0.06) * on);
    cairo_set_source(cr, glow);
    cairo_rectangle(cr, 0.0, h - 8.0, w, 8.0);
    cairo_fill(cr);
    cairo_pattern_destroy(glow);
    cairo_pattern_t *line = cairo_pattern_create_linear(0.0, 0.0, w, 0.0);
    double la = (0.62 + b->pulse * 0.22) * on;
    cairo_pattern_add_color_stop_rgba(line, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_pattern_add_color_stop_rgba(line, 0.08, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, la * 0.35);
    cairo_pattern_add_color_stop_rgba(line, 0.5, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, la);
    cairo_pattern_add_color_stop_rgba(line, 0.92, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, la * 0.35);
    cairo_pattern_add_color_stop_rgba(line, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, line);
    cairo_rectangle(cr, 0.0, h - 1.5, w, 1.5);
    cairo_fill(cr);
    cairo_pattern_destroy(line);
    cairo_restore(cr);
}

static void draw_card_bg_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    double w = (double)width;
    double h = (double)height;
    double t = b->seed * 1.9 + (double)b->energy * 3.0;
    int dark = bsh_is_dark(b);
    BshColor card_top = mix_color(b->surface, b->accent, 0.10);
    BshColor card_bottom = mix_color(b->surface, b->bg, 0.44);
    BshColor card_border = mix_color(b->border, b->accent, 0.35);
    double a_top = dark ? 0.80 : 0.84;
    double a_bot = dark ? 0.68 : 0.74;
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 12.0);
    cairo_pattern_t *pat = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(pat, 0.0, card_top.r / 255.0, card_top.g / 255.0, card_top.b / 255.0, a_top);
    cairo_pattern_add_color_stop_rgba(pat, 1.0, card_bottom.r / 255.0, card_bottom.g / 255.0, card_bottom.b / 255.0, a_bot);
    cairo_set_source(cr, pat);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);
    cairo_save(cr);
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 12.0);
    cairo_clip(cr);
    bsh_glint(b, cr, 0.0, 0.0, w, h, t, 0.045);
    bsh_grain(cr, 0.0, 0.0, w, h, 733u + (unsigned int)(width * 3 + height), width * height / 190 + 40, dark ? 0.04 : 0.028);
    cairo_pattern_t *topline = cairo_pattern_create_linear(0.0, 0.0, w, 0.0);
    double ta = b->attune_on ? 0.70 : 0.35;
    cairo_pattern_add_color_stop_rgba(topline, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_pattern_add_color_stop_rgba(topline, 0.16, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta * 0.5);
    cairo_pattern_add_color_stop_rgba(topline, 0.5, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta);
    cairo_pattern_add_color_stop_rgba(topline, 0.84, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta * 0.5);
    cairo_pattern_add_color_stop_rgba(topline, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, topline);
    cairo_rectangle(cr, 0.0, 0.5, w, 1.5);
    cairo_fill(cr);
    cairo_pattern_destroy(topline);
    cairo_set_source_rgba(cr, b->fg.r / 255.0, b->fg.g / 255.0, b->fg.b / 255.0, 0.08);
    cairo_rectangle(cr, 1.0, 2.5, w - 2.0, 1.0);
    cairo_fill(cr);
    cairo_restore(cr);
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 12.0);
    cairo_set_source_rgba(cr, card_border.r / 255.0, card_border.g / 255.0, card_border.b / 255.0, 0.58);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
}

static void draw_placard_bg_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL) return;
    double w = (double)width;
    double h = (double)height;
    int dark = bsh_is_dark(b);
    BshColor card_top = mix_color(b->surface, b->accent, 0.09);
    BshColor card_bottom = mix_color(b->surface, b->bg, 0.46);
    BshColor card_border = mix_color(b->border, b->accent, 0.38);
    BshColor hi = mix_color(b->accent, b->fg, 0.30);
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 14.0);
    cairo_pattern_t *pat = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(pat, 0.0, card_top.r / 255.0, card_top.g / 255.0, card_top.b / 255.0, dark ? 0.84 : 0.88);
    cairo_pattern_add_color_stop_rgba(pat, 1.0, card_bottom.r / 255.0, card_bottom.g / 255.0, card_bottom.b / 255.0, dark ? 0.72 : 0.78);
    cairo_set_source(cr, pat);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);
    cairo_save(cr);
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 14.0);
    cairo_clip(cr);
    double cx = w - 118.0;
    double cy = h * 0.5;
    cairo_pattern_t *glow = cairo_pattern_create_radial(cx, cy, 8.0, cx, cy, 170.0);
    cairo_pattern_add_color_stop_rgba(glow, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.20);
    cairo_pattern_add_color_stop_rgba(glow, 0.55, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, 0.07);
    cairo_pattern_add_color_stop_rgba(glow, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, glow);
    cairo_rectangle(cr, w * 0.56, 0.0, w * 0.44, h);
    cairo_fill(cr);
    cairo_pattern_destroy(glow);
    double t = b->seed * 1.7 + (double)b->energy * 2.0;
    bsh_glint(b, cr, 0.0, 0.0, w, h, t, 0.045);
    bsh_grain(cr, 0.0, 0.0, w, h, 917u + (unsigned int)(width * 5 + height), width * height / 190 + 40, dark ? 0.04 : 0.028);
    double r = 70.0;
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_pattern_t *brush = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgba(brush, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.88);
    cairo_pattern_add_color_stop_rgba(brush, 1.0, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, 0.92);
    cairo_set_source(cr, brush);
    cairo_set_line_width(cr, 8.5);
    cairo_arc(cr, cx, cy, r, 4.42, 10.05);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, 0.32);
    cairo_set_line_width(cr, 3.4);
    cairo_arc(cr, cx, cy, r - 7.5, 4.75, 9.55);
    cairo_stroke(cr);
    cairo_pattern_destroy(brush);
    BshColor dot = mix_color(hi, (BshColor){ 255, 255, 255 }, 0.18);
    double da = 10.32;
    cairo_set_source_rgba(cr, dot.r / 255.0, dot.g / 255.0, dot.b / 255.0, 0.95);
    cairo_arc(cr, cx + r * cos(da), cy + r * sin(da), 4.4, 0.0, 2.0 * BSH_PI);
    cairo_fill(cr);
    cairo_pattern_t *topline = cairo_pattern_create_linear(0.0, 0.0, w, 0.0);
    double ta = b->attune_on ? 0.72 : 0.36;
    cairo_pattern_add_color_stop_rgba(topline, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_pattern_add_color_stop_rgba(topline, 0.16, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta * 0.5);
    cairo_pattern_add_color_stop_rgba(topline, 0.5, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta);
    cairo_pattern_add_color_stop_rgba(topline, 0.84, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, ta * 0.5);
    cairo_pattern_add_color_stop_rgba(topline, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, topline);
    cairo_rectangle(cr, 0.0, 0.5, w, 1.5);
    cairo_fill(cr);
    cairo_pattern_destroy(topline);
    cairo_restore(cr);
    rounded_rect(cr, 0.5, 0.5, w - 1.0, h - 1.0, 14.0);
    cairo_set_source_rgba(cr, card_border.r / 255.0, card_border.g / 255.0, card_border.b / 255.0, 0.62);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
}

static void refresh_placard_text(Bshell *b) {
    if (b == NULL || b->placard_title == NULL) return;
    static const char *titles[6] = {
        "QUIET FRAME", "OPEN WATER", "CLEAN PAGE",
        "ROOM TO THINK", "SOFT STATIC", "NOTHING HERE"
    };
    static const char *subs[6] = {
        "A blank workspace, warm and waiting.",
        "Every good thing starts empty.",
        "The ink is still. Begin whenever.",
        "A little space for the next idea.",
        "No windows, no noise. Just calm.",
        "Ready when you are."
    };
    double sd = fabs(b->seed);
    int idx = ((int)(sd + 0.5)) % 6;
    if (idx < 0) idx += 6;
    gtk_label_set_text(GTK_LABEL(b->placard_title), titles[idx]);
    gtk_label_set_text(GTK_LABEL(b->placard_sub), subs[idx]);
    if (b->placard_meta != NULL) {
        const char *phase = "daylight";
        if (b->sky_elevation < -6.0) phase = "night sky";
        else if (b->sky_elevation < 4.0) phase = "twilight";
        else if (b->sky_elevation < 14.0) phase = "golden hour";
        else if (b->sky_elevation < 38.0) phase = "low sun";
        char meta[160];
        snprintf(meta, sizeof meta, "%s · mood %s", phase, b->mood);
        gtk_label_set_text(GTK_LABEL(b->placard_meta), meta);
    }
    if (b->placard_bg != NULL) gtk_widget_queue_draw(b->placard_bg);
}

static void apply_placard(Bshell *b) {
    if (b == NULL || b->placard_window == NULL) return;
    int show = b->ws_windows_known && b->ws_windows == 0 && !b->deck_open && !b->sess_open && !b->placard_hide;
    if (show == b->placard_shown) return;
    b->placard_shown = show;
    if (show) {
        refresh_placard_text(b);
        gtk_widget_set_visible(b->placard_window, TRUE);
        gtk_window_present(GTK_WINDOW(b->placard_window));
    } else {
        gtk_widget_set_visible(b->placard_window, FALSE);
    }
}

static void build_placard(Bshell *b) {
    GtkWidget *win = gtk_window_new();
    if (win == NULL) return;
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
    gtk_window_set_default_size(GTK_WINDOW(win), 640, 320);
    gtk_layer_init_for_window(GTK_WINDOW(win));
    gtk_layer_set_namespace(GTK_WINDOW(win), "bshell-placard");
    gtk_layer_set_layer(GTK_WINDOW(win), GTK_LAYER_SHELL_LAYER_TOP);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_margin(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_TOP, (b->monitor_height - 320) / 2);
    gtk_layer_set_margin(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_LEFT, (b->monitor_width - 640) / 2);
    gtk_layer_set_exclusive_zone(GTK_WINDOW(win), -1);
    gtk_layer_set_keyboard_mode(GTK_WINDOW(win), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
    GdkDisplay *display = gdk_display_get_default();
    if (display != NULL) {
        GListModel *mons = gdk_display_get_monitors(display);
        if (mons != NULL && g_list_model_get_n_items(mons) > 0u) {
            GdkMonitor *mon = (GdkMonitor *)g_list_model_get_item(mons, 0);
            if (mon != NULL) {
                gtk_layer_set_monitor(GTK_WINDOW(win), mon);
                g_object_unref(mon);
            }
        }
    }
    GtkWidget *overlay = gtk_overlay_new();
    GtkWidget *bg = gtk_drawing_area_new();
    gtk_widget_set_hexpand(bg, TRUE);
    gtk_widget_set_vexpand(bg, TRUE);
    gtk_widget_set_can_target(bg, FALSE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bg), draw_placard_bg_cb, b, NULL);
    gtk_overlay_set_child(GTK_OVERLAY(overlay), bg);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_start(box, 34);
    gtk_widget_set_margin_end(box, 238);
    gtk_widget_set_margin_top(box, 28);
    gtk_widget_set_margin_bottom(box, 26);
    gtk_widget_set_halign(box, GTK_ALIGN_FILL);
    gtk_widget_set_valign(box, GTK_ALIGN_FILL);
    b->placard_kicker = make_label("// QUIET WATER", "place-kicker");
    gtk_box_append(GTK_BOX(box), b->placard_kicker);
    b->placard_title = make_label("QUIET FRAME", "place-title");
    gtk_label_set_wrap(GTK_LABEL(b->placard_title), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(b->placard_title), 16);
    gtk_box_append(GTK_BOX(box), b->placard_title);
    b->placard_sub = make_label("A blank workspace, warm and waiting.", "place-sub");
    gtk_label_set_wrap(GTK_LABEL(b->placard_sub), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(b->placard_sub), 42);
    gtk_box_append(GTK_BOX(box), b->placard_sub);
    GtkWidget *space = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_vexpand(space, TRUE);
    gtk_box_append(GTK_BOX(box), space);
    GtkWidget *hints = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_valign(hints, GTK_ALIGN_END);
    static const char *keys[3] = { "SUPER R", "SUPER Q", "SUPER SHIFT O" };
    static const char *labels[3] = { "launch", "terminal", "mood" };
    for (int i = 0; i < 3; i++) {
        GtkWidget *h = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
        gtk_widget_set_valign(h, GTK_ALIGN_CENTER);
        GtkWidget *cap = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        gtk_widget_add_css_class(cap, "place-key");
        GtkWidget *kt = gtk_label_new(keys[i]);
        gtk_widget_add_css_class(kt, "place-key-text");
        gtk_box_append(GTK_BOX(cap), kt);
        gtk_box_append(GTK_BOX(h), cap);
        GtkWidget *hl = gtk_label_new(labels[i]);
        gtk_widget_add_css_class(hl, "place-hint");
        gtk_widget_set_valign(hl, GTK_ALIGN_CENTER);
        gtk_box_append(GTK_BOX(h), hl);
        gtk_box_append(GTK_BOX(hints), h);
    }
    gtk_box_append(GTK_BOX(box), hints);
    b->placard_meta = make_label("", "place-meta");
    gtk_widget_set_margin_top(b->placard_meta, 4);
    gtk_box_append(GTK_BOX(box), b->placard_meta);
    gtk_widget_set_can_target(box, FALSE);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), box);
    gtk_window_set_child(GTK_WINDOW(win), overlay);
    gtk_widget_set_visible(win, FALSE);
    b->placard_window = win;
    b->placard_bg = bg;
    refresh_placard_text(b);
}

static void draw_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    cairo_set_source_rgba(cr, b->bg.r / 255.0, b->bg.g / 255.0, b->bg.b / 255.0, 0.72);
    cairo_paint(cr);
    cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.85);
    cairo_rectangle(cr, 0.0, (double)height - 1.5, (double)width, 1.5);
    cairo_fill(cr);
}

static gboolean close_request_cb(GtkWindow *window, gpointer user_data) {
    (void)window;
    Bshell *b = (Bshell *)user_data;
    if (b != NULL) b->closed = 1;
    return FALSE;
}

static gboolean destroy_cb(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    Bshell *b = (Bshell *)user_data;
    if (b != NULL && !b->destroying) b->closed = 1;
    return FALSE;
}

static int parse_hex_color(const char *s, double *r, double *g, double *b) {
    BshColor c = parse_hex(s, (BshColor){ -1, -1, -1 });
    if (c.r < 0) return -1;
    *r = (double)c.r / 255.0;
    *g = (double)c.g / 255.0;
    *b = (double)c.b / 255.0;
    return 0;
}

static void socket_path_of(char *out, size_t cap) {
    const char *rt = getenv("XDG_RUNTIME_DIR");
    if (rt != NULL && rt[0] != '\0') snprintf(out, cap, "%s/bshell.sock", rt);
    else snprintf(out, cap, "/tmp/bshell.sock");
}

static int parse_ipc_line(Bshell *b, const char *line) {
    char buf[256];
    snprintf(buf, sizeof buf, "%s", line != NULL ? line : "");
    char *args[8];
    int argc = 0;
    char *save = NULL;
    char *tok = strtok_r(buf, " \t\r\n", &save);
    while (tok != NULL && argc < 8) {
        args[argc++] = tok;
        tok = strtok_r(NULL, " \t\r\n", &save);
    }
    if (argc < 2) return 0;
    const char *target = args[0];
    const char *func = args[1];
    if (strcmp(target, "shell") == 0 && strcmp(func, "closeAll") == 0) push_event(b, EV_CLOSE_ALL, 0);
    else if (strcmp(target, "workspace") == 0) {
        int id = atoi(func);
        if (id >= 1 && id <= 10) push_event(b, EV_WORKSPACE, id);
    }
    else if (strcmp(target, "calendar") == 0) {
        if (strcmp(func, "toggle") == 0) push_event(b, EV_CAL_TOGGLE, 0);
        else if (strcmp(func, "open") == 0) push_event(b, EV_CAL_OPEN, 0);
        else if (strcmp(func, "close") == 0) push_event(b, EV_CAL_CLOSE, 0);
    } else if (strcmp(target, "controls") == 0) {
        if (strcmp(func, "toggle") == 0) push_event(b, EV_CTL_TOGGLE, 0);
        else if (strcmp(func, "open") == 0) push_event(b, EV_CTL_OPEN, 0);
        else if (strcmp(func, "close") == 0) push_event(b, EV_CTL_CLOSE, 0);
    } else if (strcmp(target, "session") == 0) {
        if (strcmp(func, "toggle") == 0) push_event(b, EV_SESSION_TOGGLE, 0);
        else if (strcmp(func, "open") == 0) push_event(b, EV_SESSION_OPEN, 0);
        else if (strcmp(func, "close") == 0) push_event(b, EV_SESSION_CLOSE, 0);
    } else if (strcmp(target, "mic") == 0 && strcmp(func, "toggle") == 0) push_event(b, EV_MIC_TOGGLE, 0);
    else if (strcmp(target, "media") == 0) {
        if (strcmp(func, "playPause") == 0) push_event(b, EV_MEDIA_TOGGLE, 0);
        else if (strcmp(func, "next") == 0) push_event(b, EV_MEDIA_NEXT, 0);
        else if (strcmp(func, "previous") == 0) push_event(b, EV_MEDIA_PREV, 0);
    } else if (strcmp(target, "weather") == 0 && strcmp(func, "refresh") == 0) push_event(b, EV_WEATHER_REFRESH, 0);
    else if (strcmp(target, "deck") == 0) {
        if (strcmp(func, "close") == 0) push_event(b, EV_DECK_CLOSE, 0);
        else if (strcmp(func, "calendar") == 0) push_event(b, EV_DECK_TAB, 0);
        else if (strcmp(func, "controls") == 0) push_event(b, EV_DECK_TAB, 1);
        else if (strcmp(func, "media") == 0) push_event(b, EV_DECK_TAB, 2);
        else if (strcmp(func, "open") == 0 || strcmp(func, "toggle") == 0) push_event(b, EV_CAL_TOGGLE, 0);
    }
    return 1;
}

static void on_ipc_accept(GObject *source, GAsyncResult *res, gpointer user_data) {
    Bshell *b = (Bshell *)user_data;
    GError *err = NULL;
    GSocketConnection *conn = g_socket_listener_accept_finish(G_SOCKET_LISTENER(source), res, NULL, &err);
    if (err != NULL) g_error_free(err);
    if (conn != NULL) {
        GInputStream *in = g_io_stream_get_input_stream(G_IO_STREAM(conn));
        char buf[256];
        gsize n = 0;
        while (n + 1 < sizeof buf) {
            gssize r = g_input_stream_read(in, buf + n, sizeof buf - 1 - n, NULL, NULL);
            if (r <= 0) break;
            n += (gsize)r;
            if (memchr(buf, '\n', n) != NULL) break;
        }
        buf[n] = '\0';
        if (b != NULL && !b->closed) parse_ipc_line(b, buf);
        g_io_stream_close(G_IO_STREAM(conn), NULL, NULL);
        g_object_unref(conn);
    }
    if (b != NULL && !b->closed && b->listener != NULL && b->ipc_cancel != NULL) {
        g_socket_listener_accept_async(b->listener, b->ipc_cancel, on_ipc_accept, b);
    }
}

static void start_ipc_server(Bshell *b) {
    socket_path_of(b->socket_path, sizeof b->socket_path);
    unlink(b->socket_path);
    b->listener = g_socket_listener_new();
    if (b->listener == NULL) return;
    GSocketAddress *addr = g_unix_socket_address_new_with_type(b->socket_path, -1, G_UNIX_SOCKET_ADDRESS_PATH);
    GError *err = NULL;
    if (!g_socket_listener_add_address(b->listener, addr, G_SOCKET_TYPE_STREAM, G_SOCKET_PROTOCOL_DEFAULT, NULL, NULL, &err)) {
        if (err != NULL) g_error_free(err);
        g_object_unref(addr);
        g_object_unref(b->listener);
        b->listener = NULL;
        return;
    }
    g_object_unref(addr);
    b->ipc_cancel = g_cancellable_new();
    g_socket_listener_accept_async(b->listener, b->ipc_cancel, on_ipc_accept, b);
}

static void on_backdrop_clicked(GtkGestureClick *gesture, int n_press, double x, double y, gpointer user_data) {
    (void)gesture; (void)n_press; (void)x; (void)y;
    GtkWidget *w = GTK_WIDGET(user_data);
    Bshell *b = (Bshell *)g_object_get_data(G_OBJECT(w), "bshell");
    int action = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(w), "action"));
    if (b != NULL) push_event(b, action, 0);
}

static void attach_backdrop(GtkWidget *bg, Bshell *b, int action) {
    g_object_set_data(G_OBJECT(bg), "bshell", b);
    g_object_set_data(G_OBJECT(bg), "action", GINT_TO_POINTER(action));
    GtkGesture *click = gtk_gesture_click_new();
    gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(click), 1);
    g_signal_connect(click, "released", G_CALLBACK(on_backdrop_clicked), bg);
    gtk_widget_add_controller(bg, GTK_EVENT_CONTROLLER(click));
}

static void calendar_shift(Bshell *b, int delta) {
    int m = b->cal_view_month + delta;
    int y = b->cal_view_year;
    while (m < 0) { m += 12; y--; }
    while (m > 11) { m -= 12; y++; }
    b->cal_view_month = m;
    b->cal_view_year = y;
    gtk_label_set_text(GTK_LABEL(b->cal_month_label), "");
}

static int days_in_month(int year, int month) {
    static const int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 1) {
        int leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        return leap ? 29 : 28;
    }
    return days[month];
}

static int first_weekday_mon(int year, int month) {
    struct tm tmv;
    memset(&tmv, 0, sizeof tmv);
    tmv.tm_year = year - 1900;
    tmv.tm_mon = month;
    tmv.tm_mday = 1;
    tmv.tm_isdst = -1;
    mktime(&tmv);
    int wd = tmv.tm_wday;
    return (wd + 6) % 7;
}

static const char *MONTH_NAMES[12] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };

static void calendar_refresh(Bshell *b) {
    time_t now = time(NULL);
    struct tm tmv;
    localtime_r(&now, &tmv);
    int today_y = tmv.tm_year + 1900;
    int today_m = tmv.tm_mon;
    int today_d = tmv.tm_mday;
    char month_buf[64];
    snprintf(month_buf, sizeof month_buf, "%s %d", MONTH_NAMES[b->cal_view_month], b->cal_view_year);
    for (char *q = month_buf; *q != '\0'; q++) {
        if (*q >= 'a' && *q <= 'z') *q = (char)(*q - 'a' + 'A');
    }
    gtk_label_set_text(GTK_LABEL(b->cal_month_label), month_buf);
    int lead = first_weekday_mon(b->cal_view_year, b->cal_view_month);
    int dim = days_in_month(b->cal_view_year, b->cal_view_month);
    for (int i = 0; i < 42; i++) {
        GtkWidget *lab = b->cal_day_labels[i];
        int day = i - lead + 1;
        if (day < 1 || day > dim) {
            gtk_label_set_text(GTK_LABEL(lab), "");
            gtk_widget_remove_css_class(lab, "cal-today");
            gtk_widget_remove_css_class(lab, "cal-weekend");
            continue;
        }
        char buf[8];
        snprintf(buf, sizeof buf, "%d", day);
        gtk_label_set_text(GTK_LABEL(lab), buf);
        int is_today = (b->cal_view_year == today_y && b->cal_view_month == today_m && day == today_d);
        set_class_flag(lab, "cal-today", is_today);
        set_class_flag(lab, "cal-weekend", (i % 7) >= 5 && !is_today);
    }
}

static void calendar_reset(Bshell *b) {
    time_t now = time(NULL);
    struct tm tmv;
    localtime_r(&now, &tmv);
    b->cal_view_year = tmv.tm_year + 1900;
    b->cal_view_month = tmv.tm_mon;
    calendar_refresh(b);
}

static void on_cal_shift(GtkButton *btn, gpointer user_data) {
    (void)user_data;
    Bshell *b = (Bshell *)g_object_get_data(G_OBJECT(btn), "bshell");
    int delta = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(btn), "delta"));
    if (b != NULL) { calendar_shift(b, delta); calendar_refresh(b); }
}

static GtkWidget *make_cal_shift_button(const char *text, Bshell *b, int delta) {
    GtkWidget *btn = gtk_button_new_with_label(text);
    gtk_widget_add_css_class(btn, "cal-nav");
    g_object_set_data(G_OBJECT(btn), "bshell", b);
    g_object_set_data(G_OBJECT(btn), "delta", GINT_TO_POINTER(delta));
    g_signal_connect(btn, "clicked", G_CALLBACK(on_cal_shift), NULL);
    set_pointer_cursor(btn);
    return btn;
}

static gboolean on_popup_key(GtkEventControllerKey *ctrl, guint keyval, guint keycode, GdkModifierType state, gpointer user_data) {
    (void)ctrl; (void)keycode; (void)state;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL) return FALSE;
    if (keyval == GDK_KEY_Escape) {
        if (b->deck_open) push_event(b, EV_DECK_CLOSE, 0);
        else if (b->sess_open) push_event(b, EV_SESSION_CLOSE, 0);
        return TRUE;
    }
    if (b->deck_open && b->deck_tab == 0) {
        if (keyval == GDK_KEY_Left || keyval == GDK_KEY_h) { calendar_shift(b, -1); calendar_refresh(b); return TRUE; }
        if (keyval == GDK_KEY_Right || keyval == GDK_KEY_l) { calendar_shift(b, 1); calendar_refresh(b); return TRUE; }
    }
    return FALSE;
}

static GtkWidget *make_popup_window(Bshell *b, const char *namespace_name, GtkWidget **overlay_out, GtkWidget **bg_out) {
    GtkWidget *win = gtk_window_new();
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_default_size(GTK_WINDOW(win), b->monitor_width, b->monitor_height);
    gtk_widget_add_css_class(win, "popup-root");
    gtk_layer_init_for_window(GTK_WINDOW(win));
    gtk_layer_set_namespace(GTK_WINDOW(win), namespace_name);
    gtk_layer_set_layer(GTK_WINDOW(win), GTK_LAYER_SHELL_LAYER_OVERLAY);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_BOTTOM, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(win), GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
    gtk_layer_set_exclusive_zone(GTK_WINDOW(win), -1);
    gtk_layer_set_keyboard_mode(GTK_WINDOW(win), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
    GtkWidget *overlay = gtk_overlay_new();
    GtkWidget *bg = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(bg, TRUE);
    gtk_widget_set_vexpand(bg, TRUE);
    gtk_widget_add_css_class(bg, "popup-bg");
    gtk_overlay_set_child(GTK_OVERLAY(overlay), bg);
    gtk_window_set_child(GTK_WINDOW(win), overlay);
    GtkEventController *key = gtk_event_controller_key_new();
    g_signal_connect(key, "key-pressed", G_CALLBACK(on_popup_key), b);
    gtk_widget_add_controller(win, key);
    gtk_widget_set_visible(win, FALSE);
    if (overlay_out != NULL) *overlay_out = overlay;
    if (bg_out != NULL) *bg_out = bg;
    return win;
}

static GtkWidget *make_popup_card(Bshell *b, GtkWidget *overlay, int width, GtkAlign halign, GtkAlign valign, int margin_top, int margin_right) {
    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(content, "card");
    gtk_widget_set_hexpand(content, TRUE);
    gtk_widget_set_vexpand(content, TRUE);
    GtkWidget *wrap = gtk_overlay_new();
    gtk_widget_add_css_class(wrap, "card-shell");
    gtk_widget_set_size_request(wrap, width, -1);
    GtkWidget *bg = gtk_drawing_area_new();
    gtk_widget_set_hexpand(bg, TRUE);
    gtk_widget_set_vexpand(bg, TRUE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bg), draw_card_bg_cb, b, NULL);
    gtk_overlay_set_child(GTK_OVERLAY(wrap), bg);
    gtk_overlay_add_overlay(GTK_OVERLAY(wrap), content);
    gtk_overlay_set_measure_overlay(GTK_OVERLAY(wrap), content, TRUE);
    gtk_widget_set_halign(wrap, halign);
    gtk_widget_set_valign(wrap, valign);
    if (margin_top > 0) gtk_widget_set_margin_top(wrap, margin_top);
    if (margin_right > 0) gtk_widget_set_margin_end(wrap, margin_right);
    if (b->card_bg_count < 8) b->card_bgs[b->card_bg_count++] = bg;
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), wrap);
    return content;
}

static GtkWidget *make_label(const char *text, const char *cls) {
    GtkWidget *lab = gtk_label_new(text != NULL ? text : "");
    gtk_label_set_xalign(GTK_LABEL(lab), 0.0f);
    if (cls != NULL) gtk_widget_add_css_class(lab, cls);
    return lab;
}

static gboolean on_cal_scroll(GtkEventControllerScroll *ctrl, double dx, double dy, gpointer user_data) {
    (void)ctrl; (void)dx;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL || dy == 0.0) return FALSE;
    calendar_shift(b, dy > 0.0 ? 1 : -1);
    calendar_refresh(b);
    return TRUE;
}

static void draw_spark_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    Bshell *b = (Bshell *)user_data;
    int idx = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(area), "idx"));
    if (b == NULL || idx < 0 || idx > 2) return;
    double w = (double)width;
    double h = (double)height;
    cairo_set_line_width(cr, 1.0);
    cairo_set_source_rgba(cr, b->border.r / 255.0, b->border.g / 255.0, b->border.b / 255.0, 0.35);
    cairo_move_to(cr, 0.0, h - 1.0);
    cairo_line_to(cr, w, h - 1.0);
    cairo_stroke(cr);
    int n = b->sys_hist_len[idx];
    if (n < 1) return;
    int pos = b->sys_hist_pos[idx];
    double xs[32];
    double ys[32];
    for (int i = 0; i < n; i++) {
        int slot = (pos - n + i + 32) % 32;
        double v = b->sys_hist[idx][slot];
        if (v < 0.0) v = 0.0;
        if (v > 100.0) v = 100.0;
        xs[i] = (n <= 1) ? w : (w * (double)i / (double)(n - 1));
        ys[i] = (h - 3.0) - (v / 100.0) * (h - 5.0) + 1.0;
    }
    cairo_pattern_t *pat = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(pat, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.22);
    cairo_pattern_add_color_stop_rgba(pat, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_move_to(cr, xs[0], h - 1.0);
    for (int i = 0; i < n; i++) cairo_line_to(cr, xs[i], ys[i]);
    cairo_line_to(cr, xs[n - 1], h - 1.0);
    cairo_close_path(cr);
    cairo_set_source(cr, pat);
    cairo_fill(cr);
    cairo_pattern_destroy(pat);
    BshColor spark_hi = mix_color(b->accent, b->fg, 0.30);
    cairo_set_source_rgba(cr, spark_hi.r / 255.0, spark_hi.g / 255.0, spark_hi.b / 255.0, 0.92);
    cairo_set_line_width(cr, 1.4);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    for (int i = 0; i < n; i++) {
        if (i == 0) cairo_move_to(cr, xs[i], ys[i]);
        else cairo_line_to(cr, xs[i], ys[i]);
    }
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, spark_hi.r / 255.0, spark_hi.g / 255.0, spark_hi.b / 255.0, 1.0);
    cairo_arc(cr, xs[n - 1], ys[n - 1], 1.8, 0.0, 2.0 * BSH_PI);
    cairo_fill(cr);
}

static GtkWidget *build_calendar_page(Bshell *b) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(page, "deck-page");
    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_vexpand(page, TRUE);
    GtkWidget *date_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    b->cal_date_label = make_label("", "cal-date");
    gtk_widget_set_hexpand(b->cal_date_label, TRUE);
    gtk_box_append(GTK_BOX(date_row), b->cal_date_label);
    GtkWidget *refresh = make_icon_button("󰑐", "icon-btn", b, EV_WEATHER_REFRESH, 0);
    gtk_widget_set_valign(refresh, GTK_ALIGN_CENTER);
    gtk_widget_set_tooltip_text(refresh, "Refresh weather");
    gtk_box_append(GTK_BOX(date_row), refresh);
    gtk_box_append(GTK_BOX(page), date_row);
    GtkWidget *wbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_add_css_class(wbox, "weather-box");
    b->weather_icon_label = make_label("☁", "weather-icon");
    gtk_widget_set_valign(b->weather_icon_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(wbox), b->weather_icon_label);
    b->weather_temp_label = make_label("—", "weather-temp");
    gtk_widget_set_valign(b->weather_temp_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(wbox), b->weather_temp_label);
    GtkWidget *wcol = gtk_box_new(GTK_ORIENTATION_VERTICAL, 1);
    gtk_widget_set_hexpand(wcol, TRUE);
    gtk_widget_set_valign(wcol, GTK_ALIGN_CENTER);
    b->weather_desc_label = make_label("Weather unavailable", "weather-desc");
    b->weather_hl_label = make_label("HIGH / LOW  —", "weather-hl");
    gtk_box_append(GTK_BOX(wcol), b->weather_desc_label);
    gtk_box_append(GTK_BOX(wcol), b->weather_hl_label);
    gtk_box_append(GTK_BOX(wbox), wcol);
    gtk_box_append(GTK_BOX(page), wbox);
    GtkWidget *facts = gtk_grid_new();
    gtk_grid_set_column_homogeneous(GTK_GRID(facts), TRUE);
    gtk_grid_set_column_spacing(GTK_GRID(facts), 8);
    const char *fact_titles[4] = { "RAIN", "SUNRISE", "SUNSET", "DAYLIGHT" };
    for (int i = 0; i < 4; i++) {
        GtkWidget *col = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
        GtkWidget *t = make_label(fact_titles[i], "tiny");
        b->fact_labels[i] = make_label("—", "fact-value");
        gtk_label_set_ellipsize(GTK_LABEL(b->fact_labels[i]), PANGO_ELLIPSIZE_END);
        gtk_box_append(GTK_BOX(col), t);
        gtk_box_append(GTK_BOX(col), b->fact_labels[i]);
        gtk_grid_attach(GTK_GRID(facts), col, i, 0, 1, 1);
    }
    gtk_box_append(GTK_BOX(page), facts);
    GtkWidget *csep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_add_css_class(csep, "separator");
    gtk_box_append(GTK_BOX(page), csep);
    GtkWidget *head = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    GtkWidget *msl = make_label("//", "slash");
    gtk_widget_set_valign(msl, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(head), msl);
    b->cal_month_label = make_label("", "cal-month");
    gtk_widget_set_hexpand(b->cal_month_label, TRUE);
    gtk_widget_set_valign(b->cal_month_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(head), b->cal_month_label);
    gtk_box_append(GTK_BOX(head), make_cal_shift_button("‹", b, -1));
    gtk_box_append(GTK_BOX(head), make_cal_shift_button("›", b, 1));
    gtk_box_append(GTK_BOX(page), head);
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 2);
    gtk_widget_set_hexpand(grid, TRUE);
    const char *dows[7] = { "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun" };
    for (int i = 0; i < 7; i++) {
        GtkWidget *lab = gtk_label_new(dows[i]);
        gtk_widget_add_css_class(lab, "cal-head");
        gtk_widget_set_halign(lab, GTK_ALIGN_CENTER);
        gtk_grid_attach(GTK_GRID(grid), lab, i, 0, 1, 1);
    }
    for (int i = 0; i < 42; i++) {
        GtkWidget *lab = gtk_label_new("");
        gtk_widget_add_css_class(lab, "cal-day");
        gtk_widget_set_halign(lab, GTK_ALIGN_FILL);
        gtk_widget_set_valign(lab, GTK_ALIGN_FILL);
        b->cal_day_labels[i] = lab;
        gtk_grid_attach(GTK_GRID(grid), lab, i % 7, 1 + i / 7, 1, 1);
    }
    gtk_box_append(GTK_BOX(page), grid);
    GtkEventController *scroll = gtk_event_controller_scroll_new(GTK_EVENT_CONTROLLER_SCROLL_VERTICAL);
    g_signal_connect(scroll, "scroll", G_CALLBACK(on_cal_scroll), b);
    gtk_widget_add_controller(page, scroll);
    calendar_reset(b);
    return page;
}

static GtkWidget *make_tile_icon_wrap(Bshell *b, const char *icon_text, const char *icon_class, GtkWidget **icon_out) {
    (void)b;
    GtkWidget *iwrap = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(iwrap, "row-icon-wrap");
    gtk_widget_set_valign(iwrap, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(iwrap, GTK_ALIGN_CENTER);
    GtkWidget *icon = make_label(icon_text, icon_class);
    gtk_label_set_xalign(GTK_LABEL(icon), 0.5f);
    gtk_widget_set_halign(icon, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(icon, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(icon, TRUE);
    gtk_box_append(GTK_BOX(iwrap), icon);
    if (icon_out != NULL) *icon_out = icon;
    return iwrap;
}

static GtkWidget *make_toggle_tile(Bshell *b, const char *icon_text, const char *title, GtkWidget **icon_out, GtkWidget **status_out, int action, const char *icon_class) {
    GtkWidget *btn = gtk_button_new();
    gtk_widget_add_css_class(btn, "tile");
    attach_action(btn, b, action, 0);
    g_signal_connect(btn, "clicked", G_CALLBACK(on_button_action), NULL);
    set_pointer_cursor(btn);
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_hexpand(row, TRUE);
    GtkWidget *iwrap = make_tile_icon_wrap(b, icon_text, icon_class, icon_out);
    gtk_box_append(GTK_BOX(row), iwrap);
    GtkWidget *col = gtk_box_new(GTK_ORIENTATION_VERTICAL, 1);
    gtk_widget_set_hexpand(col, TRUE);
    gtk_widget_set_valign(col, GTK_ALIGN_CENTER);
    GtkWidget *st = make_label("", "tile-value");
    gtk_label_set_ellipsize(GTK_LABEL(st), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(col), make_label(title, "tile-title"));
    gtk_box_append(GTK_BOX(col), st);
    gtk_box_append(GTK_BOX(row), col);
    gtk_button_set_child(GTK_BUTTON(btn), row);
    if (status_out != NULL) *status_out = st;
    return btn;
}

static void on_volume_changed(GtkRange *range, gpointer user_data) {
    (void)user_data;
    Bshell *b = (Bshell *)g_object_get_data(G_OBJECT(range), "bshell");
    if (b == NULL || b->updating) return;
    int val = (int)(gtk_range_get_value(range) + 0.5);
    push_event(b, EV_VOLUME_SET, val);
}

static GtkWidget *build_controls_page(Bshell *b) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_add_css_class(page, "deck-page");
    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_vexpand(page, TRUE);
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    b->bt_tile = make_toggle_tile(b, "󰂯", "BLUETOOTH", &b->bt_icon, &b->bt_status, EV_BT_TOGGLE, "row-icon-big");
    gtk_grid_attach(GTK_GRID(grid), b->bt_tile, 0, 0, 1, 1);
    b->mic_tile = make_toggle_tile(b, "󰍬", "MICROPHONE", &b->mic_icon, &b->mic_status, EV_MIC_TOGGLE, "row-icon");
    gtk_grid_attach(GTK_GRID(grid), b->mic_tile, 1, 0, 1, 1);
    GtkWidget *ts_tile = gtk_box_new(GTK_ORIENTATION_VERTICAL, 3);
    gtk_widget_add_css_class(ts_tile, "tile");
    gtk_widget_add_css_class(ts_tile, "ts-tile");
    gtk_widget_set_hexpand(ts_tile, TRUE);
    gtk_box_append(GTK_BOX(ts_tile), make_label("TAILSCALE", "tile-title"));
    GtkWidget *ts_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 7);
    b->ts_dot = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(b->ts_dot, "status-dot");
    gtk_widget_add_css_class(b->ts_dot, "dot-muted");
    gtk_widget_set_valign(b->ts_dot, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(ts_row), b->ts_dot);
    b->ts_status = make_label("", "tile-value");
    gtk_label_set_ellipsize(GTK_LABEL(b->ts_status), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(ts_row), b->ts_status);
    gtk_box_append(GTK_BOX(ts_tile), ts_row);
    gtk_grid_attach(GTK_GRID(grid), ts_tile, 0, 1, 2, 1);
    b->wifi_tile = make_toggle_tile(b, "󰤨", "WI-FI", &b->wifi_icon, &b->wifi_status, EV_WIFI_TOGGLE, "row-icon");
    gtk_widget_set_visible(b->wifi_tile, FALSE);
    gtk_grid_attach(GTK_GRID(grid), b->wifi_tile, 0, 2, 2, 1);
    gtk_box_append(GTK_BOX(page), grid);
    GtkWidget *sound = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class(sound, "row");
    GtkWidget *srow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *scol = gtk_box_new(GTK_ORIENTATION_VERTICAL, 1);
    gtk_widget_set_hexpand(scol, TRUE);
    gtk_widget_set_valign(scol, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(scol), make_label("SOUND", "tile-title"));
    GtkWidget *sdesc = make_label("Output volume", "small");
    gtk_widget_add_css_class(sdesc, "kinky");
    gtk_box_append(GTK_BOX(scol), sdesc);
    gtk_box_append(GTK_BOX(srow), scol);
    b->vol_pct = make_label("0%", "vol-value");
    gtk_widget_set_valign(b->vol_pct, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(srow), b->vol_pct);
    gtk_box_append(GTK_BOX(sound), srow);
    b->vol_scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0.0, 100.0, 1.0);
    gtk_scale_set_draw_value(GTK_SCALE(b->vol_scale), FALSE);
    gtk_scale_set_digits(GTK_SCALE(b->vol_scale), 0);
    gtk_widget_set_hexpand(b->vol_scale, TRUE);
    g_object_set_data(G_OBJECT(b->vol_scale), "bshell", b);
    g_signal_connect(b->vol_scale, "value-changed", G_CALLBACK(on_volume_changed), NULL);
    GtkWidget *slider_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 9);
    b->vol_icon = make_label("󰕿", "vol-icon");
    gtk_label_set_xalign(GTK_LABEL(b->vol_icon), 0.5f);
    gtk_widget_set_valign(b->vol_icon, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(slider_row), b->vol_icon);
    gtk_box_append(GTK_BOX(slider_row), b->vol_scale);
    gtk_box_append(GTK_BOX(sound), slider_row);
    gtk_box_append(GTK_BOX(page), sound);
    GtkWidget *sysrow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    const char *sys_titles[3] = { "CPU", "MEMORY", "TEMP" };
    GtkWidget **sys_out[3] = { &b->sys_cpu_label, &b->sys_mem_label, &b->sys_temp_label };
    for (int i = 0; i < 3; i++) {
        GtkWidget *stat = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        gtk_widget_add_css_class(stat, "mini-stat");
        gtk_widget_set_hexpand(stat, TRUE);
        gtk_box_append(GTK_BOX(stat), make_label(sys_titles[i], "mini-label"));
        GtkWidget *val = make_label("—", "mini-value");
        gtk_box_append(GTK_BOX(stat), val);
        *sys_out[i] = val;
        GtkWidget *spark = gtk_drawing_area_new();
        gtk_widget_set_size_request(spark, -1, 18);
        gtk_widget_set_hexpand(spark, TRUE);
        g_object_set_data(G_OBJECT(spark), "idx", GINT_TO_POINTER(i));
        gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(spark), draw_spark_cb, b, NULL);
        gtk_box_append(GTK_BOX(stat), spark);
        b->sys_sparks[i] = spark;
        gtk_box_append(GTK_BOX(sysrow), stat);
    }
    gtk_box_append(GTK_BOX(page), sysrow);
    return page;
}

static GtkWidget *build_media_page(Bshell *b) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(page, "deck-page");
    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_vexpand(page, TRUE);
    GtkWidget *kick = make_label("NOW PLAYING", "media-kicker");
    gtk_label_set_xalign(GTK_LABEL(kick), 0.5f);
    gtk_box_append(GTK_BOX(page), kick);
    b->media_art_stack = gtk_stack_new();
    gtk_widget_set_size_request(b->media_art_stack, 156, 156);
    gtk_widget_set_halign(b->media_art_stack, GTK_ALIGN_CENTER);
    GtkWidget *fallback = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(fallback, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(fallback, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(fallback, TRUE);
    gtk_widget_set_vexpand(fallback, TRUE);
    GtkWidget *bigicon = make_label("󰎈", "media-big-icon");
    gtk_label_set_xalign(GTK_LABEL(bigicon), 0.5f);
    gtk_widget_set_halign(bigicon, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(bigicon, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(bigicon, TRUE);
    gtk_box_append(GTK_BOX(fallback), bigicon);
    gtk_stack_add_named(GTK_STACK(b->media_art_stack), fallback, "icon");
    b->media_art_pic = gtk_picture_new();
    gtk_picture_set_content_fit(GTK_PICTURE(b->media_art_pic), GTK_CONTENT_FIT_COVER);
    gtk_widget_set_size_request(b->media_art_pic, 156, 156);
    gtk_widget_add_css_class(b->media_art_pic, "media-art-big");
    gtk_stack_add_named(GTK_STACK(b->media_art_stack), b->media_art_pic, "art");
    gtk_stack_set_visible_child_name(GTK_STACK(b->media_art_stack), "icon");
    gtk_box_append(GTK_BOX(page), b->media_art_stack);
    b->media_title = make_label("Nothing playing", "media-title-big");
    gtk_label_set_xalign(GTK_LABEL(b->media_title), 0.5f);
    gtk_label_set_ellipsize(GTK_LABEL(b->media_title), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(page), b->media_title);
    b->media_artist = make_label("—", "media-artist-big");
    gtk_label_set_xalign(GTK_LABEL(b->media_artist), 0.5f);
    gtk_label_set_ellipsize(GTK_LABEL(b->media_artist), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(page), b->media_artist);
    b->media_progress = gtk_progress_bar_new();
    gtk_widget_add_css_class(b->media_progress, "media-progress");
    gtk_widget_set_hexpand(b->media_progress, TRUE);
    gtk_box_append(GTK_BOX(page), b->media_progress);
    GtkWidget *times = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    b->media_pos_label = make_label("0:00", "media-time");
    gtk_widget_set_hexpand(b->media_pos_label, TRUE);
    b->media_len_label = make_label("0:00", "media-time");
    gtk_label_set_xalign(GTK_LABEL(b->media_len_label), 1.0f);
    gtk_box_append(GTK_BOX(times), b->media_pos_label);
    gtk_box_append(GTK_BOX(times), b->media_len_label);
    gtk_box_append(GTK_BOX(page), times);
    b->media_ctl = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_halign(b->media_ctl, GTK_ALIGN_CENTER);
    GtkWidget *prev = make_icon_button("󰒮", "media-btn-big", b, EV_MEDIA_PREV, 0);
    gtk_widget_set_tooltip_text(prev, "Previous");
    gtk_widget_add_css_class(gtk_button_get_child(GTK_BUTTON(prev)), "media-ctrl-big");
    GtkWidget *play = gtk_button_new();
    b->media_play = gtk_label_new("󰐊");
    gtk_widget_add_css_class(b->media_play, "icon");
    gtk_widget_add_css_class(b->media_play, "media-play");
    gtk_widget_add_css_class(b->media_play, "media-play-icon");
    gtk_button_set_child(GTK_BUTTON(play), b->media_play);
    gtk_widget_add_css_class(play, "media-btn-big");
    gtk_widget_add_css_class(play, "media-play-big");
    attach_action(play, b, EV_MEDIA_TOGGLE, 0);
    g_signal_connect(play, "clicked", G_CALLBACK(on_button_action), NULL);
    set_pointer_cursor(play);
    gtk_widget_set_tooltip_text(play, "Play / pause");
    GtkWidget *next = make_icon_button("󰒭", "media-btn-big", b, EV_MEDIA_NEXT, 0);
    gtk_widget_set_tooltip_text(next, "Next");
    gtk_widget_add_css_class(gtk_button_get_child(GTK_BUTTON(next)), "media-ctrl-big");
    gtk_box_append(GTK_BOX(b->media_ctl), prev);
    gtk_box_append(GTK_BOX(b->media_ctl), play);
    gtk_box_append(GTK_BOX(b->media_ctl), next);
    gtk_box_append(GTK_BOX(page), b->media_ctl);
    return page;
}

static void build_deck(Bshell *b) {
    GtkWidget *overlay = NULL;
    GtkWidget *bg = NULL;
    b->deck_window = make_popup_window(b, "bshell-deck", &overlay, &bg);
    attach_backdrop(bg, b, EV_DECK_CLOSE);
    GtkWidget *card = make_popup_card(b, overlay, 420, GTK_ALIGN_END, GTK_ALIGN_START, b->height + 8, 18);
    GtkWidget *hdr = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 7);
    GtkWidget *hs = make_label("//", "slash");
    gtk_widget_set_valign(hs, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(hdr), hs);
    GtkWidget *hlabel = make_label("CONTROL DECK", "deck-header");
    gtk_widget_set_hexpand(hlabel, TRUE);
    gtk_widget_set_valign(hlabel, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(hdr), hlabel);
    GtkWidget *close_btn = gtk_button_new_with_label("×");
    gtk_widget_add_css_class(close_btn, "deck-close");
    attach_action(close_btn, b, EV_DECK_CLOSE, 0);
    g_signal_connect(close_btn, "clicked", G_CALLBACK(on_button_action), NULL);
    set_pointer_cursor(close_btn);
    gtk_box_append(GTK_BOX(hdr), close_btn);
    gtk_box_append(GTK_BOX(card), hdr);
    GtkWidget *tabs = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
    gtk_widget_add_css_class(tabs, "tabs");
    const char *tab_names[3] = { "CALENDAR", "CONTROLS", "MEDIA" };
    for (int i = 0; i < 3; i++) {
        GtkWidget *tb = gtk_button_new();
        GtkWidget *tl = gtk_label_new(tab_names[i]);
        gtk_button_set_child(GTK_BUTTON(tb), tl);
        gtk_widget_add_css_class(tb, "tab");
        gtk_widget_set_hexpand(tb, TRUE);
        attach_action(tb, b, EV_DECK_TAB, i);
        g_signal_connect(tb, "clicked", G_CALLBACK(on_button_action), NULL);
        set_pointer_cursor(tb);
        gtk_box_append(GTK_BOX(tabs), tb);
        b->deck_tabs[i] = tb;
    }
    gtk_box_append(GTK_BOX(card), tabs);
    b->deck_stack = gtk_stack_new();
    gtk_stack_set_vhomogeneous(GTK_STACK(b->deck_stack), FALSE);
    gtk_stack_set_hhomogeneous(GTK_STACK(b->deck_stack), FALSE);
    gtk_widget_set_hexpand(b->deck_stack, TRUE);
    gtk_widget_set_vexpand(b->deck_stack, TRUE);
    b->cal_page = build_calendar_page(b);
    b->ctl_page = build_controls_page(b);
    b->media_page = build_media_page(b);
    gtk_stack_add_named(GTK_STACK(b->deck_stack), b->cal_page, "calendar");
    gtk_stack_add_named(GTK_STACK(b->deck_stack), b->ctl_page, "controls");
    gtk_stack_add_named(GTK_STACK(b->deck_stack), b->media_page, "media");
    gtk_stack_set_visible_child_name(GTK_STACK(b->deck_stack), "calendar");
    gtk_box_append(GTK_BOX(card), b->deck_stack);
    set_class_flag(b->deck_tabs[0], "tab-active", 1);
}

static void reset_session_arm(Bshell *b);

static gboolean session_arm_timeout(gpointer data) {
    Bshell *b = (Bshell *)data;
    if (b == NULL) return G_SOURCE_REMOVE;
    b->sess_timer = 0;
    reset_session_arm(b);
    return G_SOURCE_REMOVE;
}

static void reset_session_arm(Bshell *b) {
    if (b == NULL) return;
    if (b->sess_timer != 0) {
        g_source_remove(b->sess_timer);
        b->sess_timer = 0;
    }
    b->sess_pending = 0;
    const char *labels[5] = { "Lock", "Logout", "Suspend", "Reboot", "Shutdown" };
    for (int i = 0; i < 5; i++) {
        if (b->sess_buttons[i] != NULL) {
            set_class_flag(b->sess_buttons[i], "armed", 0);
            gtk_label_set_text(GTK_LABEL(b->sess_labels[i]), labels[i]);
        }
    }
}

static void on_session_clicked_real(GtkButton *btn, gpointer user_data) {
    (void)user_data;
    Bshell *b = (Bshell *)g_object_get_data(G_OBJECT(btn), "bshell");
    int action = GPOINTER_TO_INT(g_object_get_data(G_OBJECT(btn), "value"));
    if (b == NULL) return;
    if (action == 1) { push_event(b, EV_SESSION_ACTION, 1); return; }
    if (b->sess_pending != action) {
        reset_session_arm(b);
        b->sess_pending = action;
        for (int i = 0; i < 5; i++) {
            if (i + 1 == action) {
                set_class_flag(b->sess_buttons[i], "armed", 1);
                gtk_label_set_text(GTK_LABEL(b->sess_labels[i]), "Confirm");
            }
        }
        if (b->sess_timer != 0) g_source_remove(b->sess_timer);
        b->sess_timer = g_timeout_add(3000, session_arm_timeout, b);
        return;
    }
    int val = action;
    reset_session_arm(b);
    push_event(b, EV_SESSION_ACTION, val);
}

static void build_session(Bshell *b) {
    GtkWidget *overlay = NULL;
    GtkWidget *bg = NULL;
    b->sess_window = make_popup_window(b, "bshell-session", &overlay, &bg);
    gtk_widget_add_css_class(bg, "session-bg");
    attach_backdrop(bg, b, EV_SESSION_CLOSE);
    GtkWidget *card = make_popup_card(b, overlay, 620, GTK_ALIGN_CENTER, GTK_ALIGN_CENTER, 0, 0);
    b->sess_card = card;
    GtkWidget *thead = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_halign(thead, GTK_ALIGN_CENTER);
    GtkWidget *stitle = make_label("SESSION", "sess-title");
    GtkWidget *ssl = make_label("//", "slash");
    gtk_widget_set_valign(ssl, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(thead), ssl);
    gtk_box_append(GTK_BOX(thead), stitle);
    gtk_box_append(GTK_BOX(card), thead);
    GtkWidget *ssub = make_label("choose an action", "sess-sub");
    gtk_label_set_xalign(GTK_LABEL(ssub), 0.5f);
    gtk_box_append(GTK_BOX(card), ssub);
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    gtk_widget_set_halign(row, GTK_ALIGN_CENTER);
    const char *icons[5] = { "󰌾", "󰗽", "󰤄", "󰜉", "󰐥" };
    const char *labels[5] = { "Lock", "Logout", "Suspend", "Reboot", "Shutdown" };
    for (int i = 0; i < 5; i++) {
        GtkWidget *btn = gtk_button_new();
        gtk_widget_add_css_class(btn, "sess");
        GtkWidget *col = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
        gtk_widget_set_halign(col, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(col, GTK_ALIGN_CENTER);
        GtkWidget *icon = gtk_label_new(icons[i]);
        gtk_widget_add_css_class(icon, "sess-icon");
        GtkWidget *lab = gtk_label_new(labels[i]);
        gtk_widget_add_css_class(lab, "sess-label");
        gtk_box_append(GTK_BOX(col), icon);
        gtk_box_append(GTK_BOX(col), lab);
        gtk_button_set_child(GTK_BUTTON(btn), col);
        g_object_set_data(G_OBJECT(btn), "bshell", b);
        g_object_set_data(G_OBJECT(btn), "value", GINT_TO_POINTER(i + 1));
        g_signal_connect(btn, "clicked", G_CALLBACK(on_session_clicked_real), NULL);
        set_pointer_cursor(btn);
        b->sess_buttons[i] = btn;
        b->sess_labels[i] = lab;
        gtk_box_append(GTK_BOX(row), btn);
    }
    gtk_box_append(GTK_BOX(card), row);
}

static int monitor_width_default(void) {
    GdkDisplay *display = gdk_display_get_default();
    if (display == NULL) return 1920;
    GListModel *mons = gdk_display_get_monitors(display);
    if (mons == NULL || g_list_model_get_n_items(mons) == 0u) return 1920;
    GdkMonitor *mon = (GdkMonitor *)g_list_model_get_item(mons, 0);
    if (mon == NULL) return 1920;
    GdkRectangle geom;
    gdk_monitor_get_geometry(mon, &geom);
    g_object_unref(mon);
    return geom.width > 0 ? geom.width : 1920;
}

static int monitor_height_default(void) {
    GdkDisplay *display = gdk_display_get_default();
    if (display == NULL) return 1080;
    GListModel *mons = gdk_display_get_monitors(display);
    if (mons == NULL || g_list_model_get_n_items(mons) == 0u) return 1080;
    GdkMonitor *mon = (GdkMonitor *)g_list_model_get_item(mons, 0);
    if (mon == NULL) return 1080;
    GdkRectangle geom;
    gdk_monitor_get_geometry(mon, &geom);
    g_object_unref(mon);
    return geom.height > 0 ? geom.height : 1080;
}

static void on_bar_enter(GtkEventControllerMotion *ctrl, double x, double y, gpointer data) {
    (void)ctrl; (void)x; (void)y;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    b->bar_hover = 1;
    bsh_update_posture_visibility(b);
}

static void on_bar_leave(GtkEventControllerMotion *ctrl, gpointer data) {
    (void)ctrl;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    b->bar_hover = 0;
    bsh_update_posture_visibility(b);
}

static void build_bar(Bshell *b) {
    b->window = gtk_window_new();
    if (b->window == NULL) return;
    gtk_window_set_decorated(GTK_WINDOW(b->window), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(b->window), FALSE);
    gtk_layer_init_for_window(GTK_WINDOW(b->window));
    gtk_layer_set_namespace(GTK_WINDOW(b->window), "bshell-bar");
    gtk_layer_set_layer(GTK_WINDOW(b->window), GTK_LAYER_SHELL_LAYER_TOP);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
    gtk_layer_set_exclusive_zone(GTK_WINDOW(b->window), b->height);
    gtk_window_set_default_size(GTK_WINDOW(b->window), b->monitor_width, b->height);
    GdkDisplay *display = gdk_display_get_default();
    if (display != NULL) {
        GListModel *mons = gdk_display_get_monitors(display);
        if (mons != NULL && g_list_model_get_n_items(mons) > 0u) {
            GdkMonitor *mon = (GdkMonitor *)g_list_model_get_item(mons, 0);
            if (mon != NULL) {
                gtk_layer_set_monitor(GTK_WINDOW(b->window), mon);
                g_object_unref(mon);
            }
        }
    }
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    gtk_widget_add_css_class(box, "bar");
    gtk_widget_set_size_request(box, -1, b->height);
    GtkWidget *left = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_valign(left, GTK_ALIGN_CENTER);
    b->ws_canvas = gtk_drawing_area_new();
    gtk_widget_set_size_request(b->ws_canvas, 86, (int)WS_CANVAS_H);
    gtk_widget_set_valign(b->ws_canvas, GTK_ALIGN_CENTER);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->ws_canvas), draw_ws_canvas_cb, b, NULL);
    gtk_widget_set_tooltip_text(b->ws_canvas, "Switch workspace");
    gtk_widget_set_cursor_from_name(b->ws_canvas, "pointer");
    GtkGesture *ws_click = gtk_gesture_click_new();
    g_signal_connect(ws_click, "pressed", G_CALLBACK(ws_on_pressed), b);
    gtk_widget_add_controller(b->ws_canvas, GTK_EVENT_CONTROLLER(ws_click));
    GtkEventController *ws_motion = gtk_event_controller_motion_new();
    g_signal_connect(ws_motion, "motion", G_CALLBACK(ws_on_motion), b);
    g_signal_connect(ws_motion, "leave", G_CALLBACK(ws_on_leave), b);
    gtk_widget_add_controller(b->ws_canvas, ws_motion);
    gtk_box_append(GTK_BOX(left), b->ws_canvas);
    b->submap_pill = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_widget_add_css_class(b->submap_pill, "submap");
    gtk_widget_set_valign(b->submap_pill, GTK_ALIGN_CENTER);
    GtkWidget *sub_icon = gtk_label_new("󰌌");
    gtk_widget_add_css_class(sub_icon, "icon");
    b->submap_label = gtk_label_new("");
    gtk_box_append(GTK_BOX(b->submap_pill), sub_icon);
    gtk_box_append(GTK_BOX(b->submap_pill), b->submap_label);
    gtk_widget_set_visible(b->submap_pill, FALSE);
    gtk_box_append(GTK_BOX(left), b->submap_pill);
    gtk_box_append(GTK_BOX(box), left);
    GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_hexpand(spacer, TRUE);
    gtk_box_append(GTK_BOX(box), spacer);
    GtkWidget *right = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_valign(right, GTK_ALIGN_CENTER);
    b->battery_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_widget_set_valign(b->battery_box, GTK_ALIGN_CENTER);
    GtkWidget *batt_icon = make_label("󰁹", "icon");
    gtk_widget_add_css_class(batt_icon, "battery");
    b->battery_label = make_label("", "battery");
    gtk_box_append(GTK_BOX(b->battery_box), batt_icon);
    gtk_box_append(GTK_BOX(b->battery_box), b->battery_label);
    gtk_widget_set_visible(b->battery_box, FALSE);
    gtk_box_append(GTK_BOX(right), b->battery_box);
    GtkWidget *cluster = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(cluster, "right-cluster");
    gtk_widget_set_valign(cluster, GTK_ALIGN_CENTER);
    b->clock_btn = gtk_button_new();
    GtkWidget *clock_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 7);
    gtk_widget_set_valign(clock_box, GTK_ALIGN_CENTER);
    b->clock_date_label = make_label("", "clock-date");
    gtk_widget_set_valign(b->clock_date_label, GTK_ALIGN_CENTER);
    b->clock_slash_label = make_label("//", "clock-slash");
    gtk_widget_set_valign(b->clock_slash_label, GTK_ALIGN_CENTER);
    b->clock_time_label = make_label("", "clock-time");
    gtk_widget_set_valign(b->clock_time_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(clock_box), b->clock_date_label);
    gtk_box_append(GTK_BOX(clock_box), b->clock_slash_label);
    gtk_box_append(GTK_BOX(clock_box), b->clock_time_label);
    gtk_button_set_child(GTK_BUTTON(b->clock_btn), clock_box);
    gtk_widget_add_css_class(b->clock_btn, "clock");
    gtk_widget_set_valign(b->clock_btn, GTK_ALIGN_CENTER);
    attach_action(b->clock_btn, b, EV_CAL_TOGGLE, 0);
    g_signal_connect(b->clock_btn, "clicked", G_CALLBACK(on_button_action), NULL);
    set_pointer_cursor(b->clock_btn);
    gtk_widget_set_tooltip_text(b->clock_btn, "Calendar · weather");
    b->sky_arc = gtk_drawing_area_new();
    gtk_widget_add_css_class(b->sky_arc, "sky-arc");
    gtk_widget_set_size_request(b->sky_arc, 58, 26);
    gtk_widget_set_valign(b->sky_arc, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_start(b->sky_arc, 6);
    gtk_widget_set_margin_end(b->sky_arc, 2);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->sky_arc), draw_sky_arc_cb, b, NULL);
    gtk_box_append(GTK_BOX(cluster), b->sky_arc);
    gtk_box_append(GTK_BOX(cluster), b->clock_btn);
    gtk_box_append(GTK_BOX(right), cluster);
    gtk_box_append(GTK_BOX(box), right);
    b->bar_content = box;
    GtkWidget *root_overlay = gtk_overlay_new();
    b->bar_bg = gtk_drawing_area_new();
    gtk_widget_set_hexpand(b->bar_bg, TRUE);
    gtk_widget_set_vexpand(b->bar_bg, TRUE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->bar_bg), draw_bar_bg_cb, b, NULL);
    gtk_overlay_set_child(GTK_OVERLAY(root_overlay), b->bar_bg);
    gtk_overlay_add_overlay(GTK_OVERLAY(root_overlay), box);
    gtk_window_set_child(GTK_WINDOW(b->window), root_overlay);
    GtkEventController *motion = gtk_event_controller_motion_new();
    g_signal_connect(motion, "enter", G_CALLBACK(on_bar_enter), b);
    g_signal_connect(motion, "leave", G_CALLBACK(on_bar_leave), b);
    gtk_widget_add_controller(root_overlay, motion);
    g_signal_connect(b->window, "close-request", G_CALLBACK(close_request_cb), b);
    g_signal_connect(b->window, "destroy", G_CALLBACK(destroy_cb), b);
    gtk_window_present(GTK_WINDOW(b->window));
}

void *bsh_create(unsigned int height, const unsigned char *font, size_t font_len,
                 const unsigned char *accent, size_t accent_len, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    if (height < 16u || height > 256u) {
        set_err(err, err_cap, "height out of range");
        return NULL;
    }
    if (!gtk_init_check()) {
        set_err(err, err_cap, "cannot initialize GTK/Wayland display");
        return NULL;
    }
    if (!gtk_layer_is_supported()) {
        set_err(err, err_cap, "Wayland layer-shell is not available on this display");
        return NULL;
    }
    char *font_s = dup_slice(font, font_len);
    char *accent_s = dup_slice(accent, accent_len);
    Bshell *b = calloc(1u, sizeof(*b));
    if (b == NULL) {
        free(font_s); free(accent_s);
        set_err(err, err_cap, "out of memory");
        return NULL;
    }
    b->height = (int)height;
    b->font = strdup(font_s != NULL && font_s[0] != '\0' ? font_s : "OpenMono 13");
    b->font_family = calloc(1u, 128u);
    parse_font_name(b->font, b->font_family, 128u, &b->font_size);
    free(font_s);
    b->accent_r = 0.976; b->accent_g = 0.663; b->accent_b = 0.349;
    if (accent_s != NULL && accent_s[0] != '\0') {
        double r, g, bl;
        if (parse_hex_color(accent_s, &r, &g, &bl) == 0) {
            b->accent_r = r; b->accent_g = g; b->accent_b = bl;
        }
    }
    free(accent_s);
    b->bg = parse_hex("#2d2d2d", (BshColor){ 45, 45, 45 });
    b->fg = parse_hex("#cccccc", (BshColor){ 204, 204, 204 });
    b->muted = parse_hex("#b4b7b4", (BshColor){ 180, 183, 180 });
    b->accent = parse_hex("#f9a959", (BshColor){ 249, 169, 89 });
    b->accent_fg = parse_hex("#000000", (BshColor){ 0, 0, 0 });
    b->alert = parse_hex("#ef4444", (BshColor){ 239, 68, 68 });
    b->surface = parse_hex("#393939", (BshColor){ 57, 57, 57 });
    b->border = parse_hex("#6e6e6e", (BshColor){ 110, 110, 110 });
    b->pill_idle_text = parse_hex("#9e9e9e", (BshColor){ 158, 158, 158 });
    b->bar_fill = mix_color(b->bg, b->fg, 0.05);
    snprintf(b->context, sizeof b->context, "%s", "general");
    snprintf(b->mood, sizeof b->mood, "%s", "auto");
    b->posture = 0;
    b->bar_hover = 0;
    b->posture_vis = 1.0;
    b->energy = 0.30;
    b->pulse = 0.25;
    b->seed = 17.0;
    b->attune_on = 1;
    b->left = strdup("");
    b->center = strdup("");
    b->right = strdup("");
    b->media_art_path = strdup("");
    b->clock_date_text = strdup("");
    b->clock_time_text = strdup("");
    b->cal_date_source = strdup("");
    b->monitor_width = monitor_width_default();
    b->monitor_height = monitor_height_default();
    add_css_provider(b);
    start_ipc_server(b);
    start_hypr_watcher(b);
    build_bar(b);
    build_deck(b);
    build_session(b);
    build_placard(b);
    if (b->window == NULL) {
        set_err(err, err_cap, "cannot create GTK window");
        return b;
    }
    return b;
}

void bsh_set_theme(void *handle, const unsigned char *theme, size_t theme_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    char *text = dup_slice(theme, theme_len);
    if (text == NULL) return;
    char *save = NULL;
    char *line = strtok_r(text, "\n", &save);
    while (line != NULL) {
        char *eq = strchr(line, '=');
        if (eq != NULL) {
            *eq = '\0';
            const char *key = line;
            const char *val = eq + 1;
            if (strcmp(key, "bg") == 0) b->bg = parse_hex(val, b->bg);
            else if (strcmp(key, "fg") == 0) b->fg = parse_hex(val, b->fg);
            else if (strcmp(key, "muted") == 0) b->muted = parse_hex(val, b->muted);
            else if (strcmp(key, "accent") == 0) b->accent = parse_hex(val, b->accent);
            else if (strcmp(key, "accent_fg") == 0) b->accent_fg = parse_hex(val, b->accent_fg);
            else if (strcmp(key, "alert") == 0) b->alert = parse_hex(val, b->alert);
            else if (strcmp(key, "surface") == 0) b->surface = parse_hex(val, b->surface);
            else if (strcmp(key, "border") == 0) b->border = parse_hex(val, b->border);
            else if (strcmp(key, "pill_idle_text") == 0) b->pill_idle_text = parse_hex(val, b->pill_idle_text);
            else if (strcmp(key, "energy") == 0) b->energy = atof(val);
            else if (strcmp(key, "pulse") == 0) b->pulse = atof(val);
            else if (strcmp(key, "seed") == 0) b->seed = atof(val);
            else if (strcmp(key, "attune") == 0) b->attune_on = atoi(val) != 0;
            else if (strcmp(key, "reduced") == 0) b->reduced = atoi(val) != 0;
            else if (strcmp(key, "context") == 0) snprintf(b->context, sizeof b->context, "%s", val);
            else if (strcmp(key, "mood") == 0) snprintf(b->mood, sizeof b->mood, "%s", val);
            else if (strcmp(key, "sky_elevation") == 0) b->sky_elevation = atof(val);
            else if (strcmp(key, "sky_warmth") == 0) b->sky_warmth = atof(val);
            else if (strcmp(key, "sky_saturation") == 0) b->sky_saturation = atof(val);
            else if (strcmp(key, "sky_lightness") == 0) b->sky_lightness = atof(val);
            else if (strcmp(key, "sky_accent") == 0) b->sky_accent = atof(val);
        }
        line = strtok_r(NULL, "\n", &save);
    }
    free(text);
    if (b->energy < 0.0) b->energy = 0.0;
    if (b->energy > 1.0) b->energy = 1.0;
    if (b->pulse < 0.0) b->pulse = 0.0;
    if (b->pulse > 1.0) b->pulse = 1.0;
    b->bar_fill = mix_color(b->bg, b->fg, 0.05);
    if (b->sky_arc != NULL) {
        gtk_widget_queue_draw(b->sky_arc);
        char tip[160];
        snprintf(tip, sizeof tip, "sky · sun %+.0f° · warmth %+.2f", b->sky_elevation, b->sky_warmth);
        gtk_widget_set_tooltip_text(b->sky_arc, tip);
    }
    int posture = 0;
    if (strcmp(b->context, "deep-work") == 0) posture = 1;
    b->posture = posture;
    bsh_update_posture_visibility(b);
    refresh_placard_text(b);
    apply_placard(b);
    free(b->cal_date_source);
    b->cal_date_source = strdup("");
    build_css(b);
    if (b->ws_canvas != NULL) gtk_widget_queue_draw(b->ws_canvas);
    if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
    for (int i = 0; i < b->card_bg_count; i++) {
        if (b->card_bgs[i] != NULL) gtk_widget_queue_draw(b->card_bgs[i]);
    }
}

static void apply_workspace_state(Bshell *b) {
    if (b == NULL) return;
    int count = 0;
    for (int i = 0; i < 10; i++) {
        int id = i + 1;
        int occupied = b->ws_mask[i] == '1';
        int is_active = (id == b->ws_active);
        int visible = (id <= 3) || occupied || is_active;
        b->ws_visible[id] = visible ? 1 : 0;
        if (visible) count++;
    }
    if (b->ws_hover != 0 && !b->ws_visible[b->ws_hover]) b->ws_hover = 0;
    double width = count > 0 ? (double)count * WS_W + (double)(count - 1) * WS_GAP : 0.0;
    if (b->ws_canvas != NULL) {
        gtk_widget_set_size_request(b->ws_canvas, (int)(width + 0.5), (int)WS_CANVAS_H);
        ws_sync_target(b, b->reduced);
        gtk_widget_queue_draw(b->ws_canvas);
    }
}

void bsh_set_active_workspace(void *handle, int active) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL || active < 1 || active > 10) return;
    if (active != b->ws_active) {
        b->ws_active = active;
        b->ws_windows_known = 0;
        apply_placard(b);
        apply_workspace_state(b);
    }
    b->ws_optimistic_until = g_get_monotonic_time() + 300000;
    g_atomic_int_set(&b->hypr_active_new, 0);
}

void bsh_set_workspaces(void *handle, int active, const unsigned char *mask, size_t mask_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (b->ws_optimistic_until != 0) {
        if (g_get_monotonic_time() < b->ws_optimistic_until && active != b->ws_active) {
            active = b->ws_active;
        } else {
            b->ws_optimistic_until = 0;
        }
    }
    char next_mask[11];
    for (int i = 0; i < 10; i++) {
        next_mask[i] = (mask != NULL && (size_t)i < mask_len && mask[i] == '1') ? '1' : '0';
    }
    next_mask[10] = '\0';
    if (active == b->ws_active && strncmp(b->ws_mask, next_mask, 10) == 0) return;
    b->ws_active = active;
    memcpy(b->ws_mask, next_mask, 11);
    apply_workspace_state(b);
}

void bsh_set_workspace_windows(void *handle, int windows) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (windows < 0) windows = 0;
    b->ws_windows = windows;
    b->ws_windows_known = 1;
    b->placard_hide = 0;
    apply_placard(b);
}

void bsh_set_submap(void *handle, const unsigned char *submap, size_t submap_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    char *sm = dup_slice(submap, submap_len);
    if (b->submap_label != NULL) gtk_label_set_text(GTK_LABEL(b->submap_label), sm != NULL ? sm : "");
    if (b->submap_pill != NULL) gtk_widget_set_visible(b->submap_pill, (sm != NULL && sm[0] != '\0') ? TRUE : FALSE);
    free(sm);
}

void bsh_set_clock(void *handle, const unsigned char *clock, size_t clock_len, const unsigned char *date_header, size_t date_header_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    char *clk = dup_slice(clock, clock_len);
    char *date_out = strdup("");
    char *time_out = strdup("");
    if (clk != NULL && clk[0] != '\0') {
        char *last = strrchr(clk, ' ');
        if (last == NULL) {
            free(time_out);
            time_out = strdup(clk);
        } else {
            *last = '\0';
            char *date = clk;
            while (*date == ' ') date++;
            free(date_out);
            date_out = strdup(date);
            for (char *q = date_out; *q != '\0'; q++) {
                if (*q >= 'a' && *q <= 'z') *q = (char)(*q - 'a' + 'A');
            }
            free(time_out);
            time_out = strdup(last + 1);
        }
    }
    free(clk);
    if (strcmp(b->clock_date_text, date_out) != 0 || strcmp(b->clock_time_text, time_out) != 0) {
        free(b->clock_date_text);
        free(b->clock_time_text);
        b->clock_date_text = date_out;
        b->clock_time_text = time_out;
        if (!b->audio_feedback_active) {
            if (b->clock_date_label != NULL) gtk_label_set_text(GTK_LABEL(b->clock_date_label), b->clock_date_text);
            if (b->clock_time_label != NULL) gtk_label_set_text(GTK_LABEL(b->clock_time_label), b->clock_time_text);
        }
    } else {
        free(date_out);
        free(time_out);
    }
    set_calendar_date_label(b, date_header, date_header_len);
}

void bsh_set_battery(void *handle, int visible, const unsigned char *icon, size_t icon_len, const unsigned char *text, size_t text_len) {
    (void)icon; (void)icon_len;
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    gtk_widget_set_visible(b->battery_box, visible ? TRUE : FALSE);
    set_label_bytes(b->battery_label, text, text_len);
}

void bsh_set_panels(void *handle, int deck_open, int deck_tab, int sess) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    int tab = deck_tab;
    if (tab < 0) tab = 0;
    if (tab > 2) tab = 2;
    int was_open = b->deck_open;
    if (deck_open != b->deck_open || (deck_open && tab != b->deck_tab)) {
        b->deck_open = deck_open ? 1 : 0;
        if (deck_open) {
            if (!was_open && tab == 0) calendar_reset(b);
            b->deck_tab = tab;
            const char *names[3] = { "calendar", "controls", "media" };
            if (b->deck_stack != NULL) gtk_stack_set_visible_child_name(GTK_STACK(b->deck_stack), names[tab]);
            for (int i = 0; i < 3; i++) set_class_flag(b->deck_tabs[i], "tab-active", i == tab);
            if (b->deck_window != NULL) {
                gtk_layer_set_keyboard_mode(GTK_WINDOW(b->deck_window), GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
                gtk_widget_set_visible(b->deck_window, TRUE);
                gtk_window_present(GTK_WINDOW(b->deck_window));
            }
        } else if (b->deck_window != NULL) {
            gtk_widget_set_visible(b->deck_window, FALSE);
            gtk_layer_set_keyboard_mode(GTK_WINDOW(b->deck_window), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
        }
        apply_placard(b);
        set_class_flag(b->clock_btn, "active", deck_open && tab == 0);
        set_class_flag(b->clock_date_label, "on-accent", deck_open && tab == 0);
        set_class_flag(b->clock_slash_label, "on-accent", deck_open && tab == 0);
        set_class_flag(b->clock_time_label, "on-accent", deck_open && tab == 0);
    }
    if (sess != b->sess_open) {
        b->sess_open = sess ? 1 : 0;
        apply_placard(b);
        if (b->sess_window != NULL) {
            if (sess) {
                reset_session_arm(b);
                gtk_layer_set_keyboard_mode(GTK_WINDOW(b->sess_window), GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
                gtk_widget_set_visible(b->sess_window, TRUE);
                gtk_window_present(GTK_WINDOW(b->sess_window));
            } else {
                gtk_widget_set_visible(b->sess_window, FALSE);
                gtk_layer_set_keyboard_mode(GTK_WINDOW(b->sess_window), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
            }
        }
    }
}

void bsh_set_weather(void *handle,
                     const unsigned char *icon, size_t icon_len,
                     const unsigned char *temp, size_t temp_len,
                     const unsigned char *desc, size_t desc_len,
                     const unsigned char *high, size_t high_len,
                     const unsigned char *low, size_t low_len,
                     const unsigned char *rain, size_t rain_len,
                     const unsigned char *sunrise, size_t sunrise_len,
                     const unsigned char *sunset, size_t sunset_len,
                     const unsigned char *daylight, size_t daylight_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    set_label_bytes(b->weather_icon_label, icon, icon_len);
    set_label_bytes(b->weather_temp_label, temp, temp_len);
    set_label_bytes(b->weather_desc_label, desc, desc_len);
    char *hs = dup_slice(high, high_len);
    char *ls = dup_slice(low, low_len);
    char hl[128];
    snprintf(hl, sizeof hl, "HIGH %s  LOW %s", hs != NULL ? hs : "—", ls != NULL ? ls : "—");
    gtk_label_set_text(GTK_LABEL(b->weather_hl_label), hl);
    free(hs); free(ls);
    set_label_bytes(b->fact_labels[0], rain, rain_len);
    set_label_bytes(b->fact_labels[1], sunrise, sunrise_len);
    set_label_bytes(b->fact_labels[2], sunset, sunset_len);
    set_label_bytes(b->fact_labels[3], daylight, daylight_len);
}

static gboolean audio_feedback_timeout(gpointer data) {
    Bshell *b = (Bshell *)data;
    if (b == NULL) return G_SOURCE_REMOVE;
    b->audio_feedback_timer = 0;
    b->audio_feedback_active = 0;
    if (b->clock_date_label != NULL) {
        gtk_label_set_text(GTK_LABEL(b->clock_date_label), b->clock_date_text != NULL ? b->clock_date_text : "");
        gtk_widget_remove_css_class(b->clock_date_label, "feedback");
    }
    if (b->clock_time_label != NULL) {
        gtk_label_set_text(GTK_LABEL(b->clock_time_label), b->clock_time_text != NULL ? b->clock_time_text : "");
        gtk_widget_remove_css_class(b->clock_time_label, "feedback");
    }
    return G_SOURCE_REMOVE;
}

static void start_audio_feedback(Bshell *b, const char *label, const char *value) {
    if (b == NULL || b->clock_date_label == NULL || b->clock_time_label == NULL) return;
    b->audio_feedback_active = 1;
    gtk_label_set_text(GTK_LABEL(b->clock_date_label), label);
    gtk_label_set_text(GTK_LABEL(b->clock_time_label), value);
    gtk_widget_add_css_class(b->clock_time_label, "feedback");
    if (b->audio_feedback_timer != 0) g_source_remove(b->audio_feedback_timer);
    b->audio_feedback_timer = g_timeout_add(1600, audio_feedback_timeout, b);
}

void bsh_set_audio(void *handle, int volume, int muted, int mic_muted) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (b->audio_have_last && volume == b->audio_last_volume && muted == b->audio_last_muted && mic_muted == b->audio_last_mic_muted) return;
    b->updating = 1;
    if (b->vol_scale != NULL) gtk_range_set_value(GTK_RANGE(b->vol_scale), (double)volume);
    b->updating = 0;
    const char *glyph = (muted || volume <= 0) ? "󰖁" : (volume < 34 ? "󰕿" : (volume < 67 ? "󰖀" : "󰕾"));
    gtk_label_set_text(GTK_LABEL(b->vol_icon), glyph);
    char pct[16];
    snprintf(pct, sizeof pct, "%d%%", volume);
    gtk_label_set_text(GTK_LABEL(b->vol_pct), pct);
    gtk_label_set_text(GTK_LABEL(b->mic_icon), mic_muted ? "󰍭" : "󰍬");
    gtk_label_set_text(GTK_LABEL(b->mic_status), mic_muted ? "Muted" : "On");
    set_class_flag(b->mic_tile, "tile-on", !mic_muted);
    set_class_flag(b->mic_tile, "tile-alert", mic_muted);
    set_class_flag(b->mic_icon, "alert-icon", mic_muted);
    if (b->audio_have_last) {
        if (mic_muted != b->audio_last_mic_muted) {
            start_audio_feedback(b, "MIC", mic_muted ? "OFF" : "ON");
        } else if (volume != b->audio_last_volume || muted != b->audio_last_muted) {
            if (muted) start_audio_feedback(b, "VOL", "MUTE");
            else {
                char vbuf[16];
                snprintf(vbuf, sizeof vbuf, "%d%%", volume);
                start_audio_feedback(b, "VOL", vbuf);
            }
        }
    }
    b->audio_last_volume = volume;
    b->audio_last_muted = muted ? 1 : 0;
    b->audio_last_mic_muted = mic_muted ? 1 : 0;
    b->audio_have_last = 1;
}

void bsh_set_bluetooth(void *handle, int exists, int on, const unsigned char *text, size_t text_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    gtk_label_set_text(GTK_LABEL(b->bt_icon), (exists && on) ? "󰂯" : "󰂲");
    set_label_bytes(b->bt_status, text, text_len);
    set_class_flag(b->bt_tile, "tile-on", exists && on);
}

void bsh_set_wifi(void *handle, int exists, int on, const unsigned char *text, size_t text_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (b->wifi_tile != NULL) gtk_widget_set_visible(b->wifi_tile, exists ? TRUE : FALSE);
    if (!exists) return;
    gtk_label_set_text(GTK_LABEL(b->wifi_icon), on ? "󰤨" : "󰤭");
    set_label_bytes(b->wifi_status, text, text_len);
    set_class_flag(b->wifi_tile, "tile-on", on);
}

void bsh_set_tailscale(void *handle, int ready, int up, int state, const unsigned char *text, size_t text_len) {
    (void)ready;
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    set_label_bytes(b->ts_status, text, text_len);
    gtk_widget_remove_css_class(b->ts_dot, "dot-up");
    gtk_widget_remove_css_class(b->ts_dot, "dot-warn");
    gtk_widget_remove_css_class(b->ts_dot, "dot-muted");
    if (state == 1) gtk_widget_add_css_class(b->ts_dot, "dot-up");
    else if (state == 2) gtk_widget_add_css_class(b->ts_dot, "dot-warn");
    else gtk_widget_add_css_class(b->ts_dot, "dot-muted");
    if (!ready) gtk_widget_add_css_class(b->ts_dot, "dot-muted");
    (void)up;
}

static void load_media_art(Bshell *b, const char *path) {
    if (b == NULL || b->media_art_stack == NULL) return;
    const char *wanted = path != NULL ? path : "";
    if (b->media_art_path != NULL && strcmp(b->media_art_path, wanted) == 0) return;
    free(b->media_art_path);
    b->media_art_path = strdup(wanted);
    if (wanted[0] == '\0') {
        gtk_stack_set_visible_child_name(GTK_STACK(b->media_art_stack), "icon");
        return;
    }
    GError *err = NULL;
    GdkTexture *tex = gdk_texture_new_from_filename(wanted, &err);
    if (tex == NULL) {
        if (err != NULL) g_error_free(err);
        gtk_stack_set_visible_child_name(GTK_STACK(b->media_art_stack), "icon");
        return;
    }
    gtk_picture_set_paintable(GTK_PICTURE(b->media_art_pic), GDK_PAINTABLE(tex));
    g_object_unref(tex);
    gtk_stack_set_visible_child_name(GTK_STACK(b->media_art_stack), "art");
}

void bsh_set_media(void *handle, int present, int playing, const unsigned char *title, size_t title_len, const unsigned char *artist, size_t artist_len, const unsigned char *art, size_t art_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (!present) {
        if (b->media_title != NULL) gtk_label_set_text(GTK_LABEL(b->media_title), "Nothing playing");
        if (b->media_artist != NULL) gtk_label_set_text(GTK_LABEL(b->media_artist), "—");
        if (b->media_play != NULL) gtk_label_set_text(GTK_LABEL(b->media_play), "󰐊");
        load_media_art(b, "");
        if (b->media_progress != NULL) gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(b->media_progress), 0.0);
        if (b->media_pos_label != NULL) gtk_label_set_text(GTK_LABEL(b->media_pos_label), "0:00");
        if (b->media_len_label != NULL) gtk_label_set_text(GTK_LABEL(b->media_len_label), "0:00");
        return;
    }
    set_label_bytes(b->media_title, title, title_len);
    set_label_bytes(b->media_artist, artist, artist_len);
    if (b->media_play != NULL) gtk_label_set_text(GTK_LABEL(b->media_play), playing ? "󰏤" : "󰐊");
    char *art_path = dup_slice(art, art_len);
    load_media_art(b, art_path != NULL ? art_path : "");
    free(art_path);
}

static void fmt_ms_time(char *buf, size_t cap, unsigned long long ms) {
    unsigned long long s = ms / 1000ull;
    unsigned long long h = s / 3600ull;
    unsigned long long m = (s % 3600ull) / 60ull;
    unsigned long long sec = s % 60ull;
    if (h > 0ull) snprintf(buf, cap, "%llu:%02llu:%02llu", h, m, sec);
    else snprintf(buf, cap, "%llu:%02llu", m, sec);
}

void bsh_set_media_progress(void *handle, unsigned long long pos_ms, unsigned long long len_ms) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    double frac = (len_ms > 0ull) ? ((double)pos_ms / (double)len_ms) : 0.0;
    if (frac < 0.0) frac = 0.0;
    if (frac > 1.0) frac = 1.0;
    if (b->media_progress != NULL) gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(b->media_progress), frac);
    char pbuf[32], lbuf[32];
    fmt_ms_time(pbuf, sizeof pbuf, pos_ms);
    fmt_ms_time(lbuf, sizeof lbuf, len_ms);
    if (b->media_pos_label != NULL) gtk_label_set_text(GTK_LABEL(b->media_pos_label), pbuf);
    if (b->media_len_label != NULL) gtk_label_set_text(GTK_LABEL(b->media_len_label), lbuf);
}

static void bsh_push_sys_hist(Bshell *b, int idx, const unsigned char *raw, size_t len) {
    if (b == NULL || idx < 0 || idx > 2 || raw == NULL || len == 0) return;
    char buf[64];
    size_t n = len < sizeof buf - 1 ? len : sizeof buf - 1;
    for (size_t i = 0; i < n; i++) buf[i] = (char)raw[i];
    buf[n] = '\0';
    double v = atof(buf);
    if (!isfinite(v)) v = 0.0;
    if (v < 0.0) v = 0.0;
    if (v > 100.0) v = 100.0;
    int pos = b->sys_hist_pos[idx];
    b->sys_hist[idx][pos] = v;
    b->sys_hist_pos[idx] = (pos + 1) % 32;
    if (b->sys_hist_len[idx] < 32) b->sys_hist_len[idx]++;
    if (b->sys_sparks[idx] != NULL) gtk_widget_queue_draw(b->sys_sparks[idx]);
}

void bsh_set_system(void *handle, const unsigned char *cpu, size_t cpu_len, const unsigned char *mem, size_t mem_len, const unsigned char *temp, size_t temp_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    set_label_bytes(b->sys_cpu_label, cpu, cpu_len);
    set_label_bytes(b->sys_mem_label, mem, mem_len);
    set_label_bytes(b->sys_temp_label, temp, temp_len);
    bsh_push_sys_hist(b, 0, cpu, cpu_len);
    bsh_push_sys_hist(b, 1, mem, mem_len);
    bsh_push_sys_hist(b, 2, temp, temp_len);
}

static int parse_ws_name_id(const char *s) {
    while (*s == ' ') s++;
    if (*s < '0' || *s > '9') return 0;
    int v = 0;
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        if (v > 9999) return 0;
        s++;
    }
    return v;
}

static void hypr_apply_active_event(Bshell *b, const char *line) {
    int id = 0;
    if (strncmp(line, "workspace>>", strlen("workspace>>")) == 0) {
        id = parse_ws_name_id(line + strlen("workspace>>"));
    } else if (strncmp(line, "workspacev2>>", strlen("workspacev2>>")) == 0) {
        id = parse_ws_name_id(line + strlen("workspacev2>>"));
    } else if (strncmp(line, "focusedmon>>", strlen("focusedmon>>")) == 0) {
        const char *comma = strchr(line + strlen("focusedmon>>"), ',');
        if (comma != NULL) id = parse_ws_name_id(comma + 1);
    } else if (strncmp(line, "focusedmonv2>>", strlen("focusedmonv2>>")) == 0) {
        const char *comma = strchr(line + strlen("focusedmonv2>>"), ',');
        if (comma != NULL) id = parse_ws_name_id(comma + 1);
    }
    if (id >= 1 && id <= 10) g_atomic_int_set(&b->hypr_active_new, id);
}

static int hypr_event_relevant(const char *line) {
    static const char *prefixes[] = {
        "createworkspace>>", "destroyworkspace>>",
        "moveworkspace>>", "renameworkspace>>", "openwindow>>", "closewindow>>",
        "movewindow>>", "movewindowv2>>", "submap>>", "activespecial>>",
        "monitoradded>>", "monitorremoved>>",
        "workspace>>", "workspacev2>>", "focusedmon>>", "focusedmonv2>>"
    };
    for (size_t i = 0; i < sizeof(prefixes) / sizeof(prefixes[0]); i++) {
        if (strncmp(line, prefixes[i], strlen(prefixes[i])) == 0) return 1;
    }
    return 0;
}

static gpointer hypr_event_thread(gpointer data) {
    Bshell *b = (Bshell *)data;
    while (!g_atomic_int_get(&b->hypr_stop)) {
        int fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (fd < 0) {
            g_usleep(300000);
            continue;
        }
        struct sockaddr_un addr;
        memset(&addr, 0, sizeof addr);
        addr.sun_family = AF_UNIX;
        snprintf(addr.sun_path, sizeof addr.sun_path, "%s", b->hypr_socket);
        if (connect(fd, (struct sockaddr *)&addr, sizeof addr) != 0) {
            close(fd);
            g_usleep(300000);
            continue;
        }
        char pending[8192];
        size_t plen = 0;
        while (!g_atomic_int_get(&b->hypr_stop)) {
            struct pollfd pfd;
            pfd.fd = fd;
            pfd.events = POLLIN;
            pfd.revents = 0;
            int pr = poll(&pfd, 1, 150);
            if (pr < 0) {
                if (errno == EINTR) continue;
                break;
            }
            if (pr == 0) continue;
            if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) break;
            char buf[4096];
            ssize_t n = recv(fd, buf, sizeof buf, 0);
            if (n <= 0) break;
            for (ssize_t i = 0; i < n; i++) {
                char c = buf[i];
                if (c == '\n') {
                    pending[plen] = '\0';
                    hypr_apply_active_event(b, pending);
                    if (strncmp(pending, "openwindow>>", strlen("openwindow>>")) == 0) b->placard_hide = 1;
                    if (hypr_event_relevant(pending)) g_atomic_int_set(&b->hypr_dirty, 1);
                    plen = 0;
                } else if (plen < sizeof(pending) - 1) {
                    pending[plen++] = c;
                } else {
                    plen = 0;
                }
            }
        }
        close(fd);
        if (!g_atomic_int_get(&b->hypr_stop)) g_usleep(200000);
    }
    return NULL;
}

static void start_hypr_watcher(Bshell *b) {
    const char *rt = getenv("XDG_RUNTIME_DIR");
    const char *sig = getenv("HYPRLAND_INSTANCE_SIGNATURE");
    if (rt == NULL || sig == NULL || rt[0] == '\0' || sig[0] == '\0') return;
    b->hypr_socket = g_strdup_printf("%s/hypr/%s/.socket2.sock", rt, sig);
    b->hypr_thread = g_thread_new("bshell-hypr", hypr_event_thread, b);
}

long long bsh_poll_event(void *handle) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return 0;
    if (g_atomic_int_compare_and_exchange(&b->hypr_dirty, 1, 0)) return (long long)EV_HYPR_REFRESH * 1000LL;
    if (b->event_count <= 0) return 0;
    int val = b->events[b->event_head];
    b->event_head = (b->event_head + 1) % 64;
    b->event_count--;
    return (long long)val;
}

int bsh_test_base_font_css(const unsigned char *font, size_t font_len, char *out, size_t cap) {
    char *font_s = dup_slice(font, font_len);
    char family[128];
    int size = 0;
    parse_font_name(font_s, family, sizeof family, &size);
    free(font_s);
    GString *css = g_string_new("");
    BshColor fg = { 0, 0, 0 };
    append_base_font_css(css, family, size, fg);
    int rc = snprintf(out, cap, "%s", css->str);
    g_string_free(css, TRUE);
    return rc;
}

int bsh_test_load_art(const unsigned char *path, size_t path_len) {
    char *p = dup_slice(path, path_len);
    if (p == NULL) return -1;
    GError *err = NULL;
    GdkTexture *tex = gdk_texture_new_from_filename(p, &err);
    free(p);
    if (err != NULL) g_error_free(err);
    if (tex == NULL) return 1;
    g_object_unref(tex);
    return 0;
}

int bsh_pump(void *handle) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL || b->closed) return 0;
    int act = g_atomic_int_get(&b->hypr_active_new);
    if (act > 0 && g_atomic_int_compare_and_exchange(&b->hypr_active_new, act, 0)) {
        b->ws_optimistic_until = 0;
        if (act != b->ws_active) {
            b->ws_active = act;
            b->ws_windows_known = 0;
            apply_placard(b);
            apply_workspace_state(b);
        }
        if (b->placard_hide && b->placard_shown) {
            b->ws_windows_known = 0;
            apply_placard(b);
        }
    }
    GMainContext *ctx = g_main_context_default();
    while (g_main_context_pending(ctx)) {
        if (!g_main_context_iteration(ctx, FALSE)) break;
    }
    return b->closed ? 0 : 1;
}

int bsh_ipc_send(const unsigned char *msg, size_t msg_len) {
    char path[256];
    socket_path_of(path, sizeof path);
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return 1;
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof addr);
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof addr.sun_path, "%s", path);
    if (connect(fd, (struct sockaddr *)&addr, sizeof addr) != 0) {
        close(fd);
        return 1;
    }
    size_t sent = 0;
    while (sent < msg_len) {
        ssize_t n;
#ifdef MSG_NOSIGNAL
        n = send(fd, msg + sent, msg_len - sent, MSG_NOSIGNAL);
#else
        n = write(fd, msg + sent, msg_len - sent);
#endif
        if (n <= 0) {
            if (errno == EINTR) continue;
            close(fd);
            return 1;
        }
        sent += (size_t)n;
    }
    close(fd);
    return 0;
}

void bsh_spawn_async(const unsigned char *cmd, size_t cmd_len) {
    char *text = dup_slice(cmd, cmd_len);
    if (text == NULL) return;
    GError *err = NULL;
    g_spawn_command_line_async(text, &err);
    if (err != NULL) g_error_free(err);
    free(text);
}

void bsh_destroy(void *handle) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    b->closed = 1;
    b->destroying = 1;
    if (b->vis_timer != 0) { g_source_remove(b->vis_timer); b->vis_timer = 0; }
    if (b->sess_timer != 0) { g_source_remove(b->sess_timer); b->sess_timer = 0; }
    if (b->audio_feedback_timer != 0) { g_source_remove(b->audio_feedback_timer); b->audio_feedback_timer = 0; }
    if (b->ws_anim_timer != 0) { g_source_remove(b->ws_anim_timer); b->ws_anim_timer = 0; }
    g_atomic_int_set(&b->hypr_stop, 1);
    if (b->hypr_thread != NULL) {
        g_thread_join(b->hypr_thread);
        b->hypr_thread = NULL;
    }
    if (b->ipc_cancel != NULL) g_cancellable_cancel(b->ipc_cancel);
    if (b->listener != NULL) {
        g_socket_listener_close(b->listener);
        g_object_unref(b->listener);
        b->listener = NULL;
    }
    if (b->ipc_cancel != NULL) {
        g_object_unref(b->ipc_cancel);
        b->ipc_cancel = NULL;
    }
    GMainContext *ctx = g_main_context_default();
    while (g_main_context_pending(ctx)) g_main_context_iteration(ctx, FALSE);
    if (b->socket_path[0] != '\0') unlink(b->socket_path);
    GtkWidget *wins[3] = { b->deck_window, b->sess_window, b->window };
    for (int i = 0; i < 3; i++) {
        if (wins[i] != NULL) gtk_window_destroy(GTK_WINDOW(wins[i]));
    }
    while (g_main_context_pending(ctx)) g_main_context_iteration(ctx, FALSE);
    if (b->css != NULL) {
        GdkDisplay *display = gdk_display_get_default();
        if (display != NULL) gtk_style_context_remove_provider_for_display(display, GTK_STYLE_PROVIDER(b->css));
        g_object_unref(b->css);
        b->css = NULL;
    }
    free(b->left); free(b->center); free(b->right); free(b->font); free(b->font_family);
    free(b->media_art_path);
    free(b->clock_date_text); free(b->clock_time_text); free(b->cal_date_source);
    g_free(b->hypr_socket);
    free(b);
}
