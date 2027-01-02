#define _POSIX_C_SOURCE 200809L
#include <gtk/gtk.h>
#include <cairo.h>
#include <gtk4-layer-shell.h>
#include <graphene.h>
#include <pango/pangocairo.h>
#include <gdk/gdkkeysyms.h>
#include <gio/gio.h>
#include <gio/gunixsocketaddress.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <poll.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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
    BshColor glow_rim;
    BshColor glow_sun;
    BshColor glow_bloom;
    BshColor pill_idle_text;
    BshColor bar_fill;
    BshColor base_bg;
    BshColor base_fg;
    BshColor base_muted;
    BshColor base_accent;
    BshColor base_accent_fg;
    BshColor base_alert;
    BshColor base_surface;
    BshColor base_border;
    BshColor base_glow_rim;
    BshColor base_glow_sun;
    BshColor base_glow_bloom;
    BshColor base_pill_idle_text;
    int sunrise_min;
    int sunset_min;
    int atmo_have_sun;
    double atmo_refresh_at;
    double scene_tempo;
    double scene_heat;
    double scene_horizon;
    double scene_pressure;
    double scene_idle;
    double focus_dim;
    double focus_target;
    double focus_applied;
    double rim_pulse;
    double rim_pulse_at;
    int rim_pulse_ok;
    double hover_anim;
    double deck_anim;
    double sess_anim;
    double ui_last;
    double ui_time;
    guint ui_timer;
    GtkWidget *sess_wrap;
    GtkCssProvider *css;
    GtkWidget *bar_bg;
    cairo_surface_t *stone_surface;
    cairo_surface_t *emblem_surface;
    cairo_surface_t *bar_surface;
    GtkWidget *root_overlay;
    GtkWidget *left_box;
    GtkWidget *right_cluster;
    GtkWidget *card_bgs[8];
    int card_bg_count;
    GtkWidget *clock_date_label;
    GtkWidget *clock_time_label;
    GtkWidget *ws_rail;
    GtkWidget *ws_buttons[10];
    GtkWidget *pill_window;
    GtkWidget *pill_box;
    GtkWidget *media_chip;
    GtkWidget *bar_weather_btn;
    GtkWidget *bar_weather_icon;
    GtkWidget *bar_weather_temp;
    GtkWidget *bar_weather_desc;
    int weather_bar_ready;
    int wx_pattern;
    double site_lat;
    double site_lon;
    int have_site;
    int overview_open;
    int pill_visible;
    int pill_pinned;
    int pill_hover;
    int pill_panel_hold;
    guint pill_timer;
    int media_playing;
    int ws_active;
    gint64 ws_optimistic_until;
    char ws_mask[16];
    GtkWidget *submap_pill;
    GtkWidget *submap_label;
    GtkWidget *battery_box;
    GtkWidget *battery_label;
    GtkWidget *clock_btn;
    GtkWidget *session_btn;
    GtkWidget *deck_window;
    GtkWidget *deck_wrap;
    GtkWidget *deck_stack;
    GtkWidget *deck_tabs[2];
    GtkWidget *deck_title;
    GtkWidget *cal_page;
    GtkWidget *ctl_page;
    int deck_open;
    int deck_tab;
    GtkWidget *vol_ctl;
    GtkWidget *vol_gauge;
    GtkWidget *battery_gauge;
    int battery_level;
    GtkWidget *vol_ctl_icon;
    GtkWidget *vol_ctl_pct;
    GtkWidget *ts_indicator;
    int volume_value;
    int volume_muted;
    int volume_mic_muted;
    double vol_scroll_accum;
    int ts_ready;
    int ts_up;
    int ts_state;
    GtkWidget *cal_date_label;
    GtkWidget *agenda_box;
    GtkWidget *agenda_title_label;
    GtkWidget *agenda_meta_label;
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
    GtkWidget *vol_icon;
    GtkWidget *vol_pct;
    GtkWidget *vol_scale;
    GtkWidget *mic_tile;
    GtkWidget *mic_icon;
    GtkWidget *mic_status;
    GtkWidget *sys_cpu_label;
    GtkWidget *sys_mem_label;
    GtkWidget *sys_temp_label;
    GtkWidget *sys_sparks[3];
    double sys_hist[3][32];
    int sys_hist_len[3];
    int sys_hist_pos[3];
    char *clock_date_text;
    char *clock_time_text;
    char *cal_date_source;
    guint audio_feedback_timer;
    int audio_feedback_active;
    int audio_have_last;
    int audio_last_volume;
    int audio_last_muted;
    int audio_last_mic_muted;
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
    int reload_requested;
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
    int win_present;
    int win_x;
    int win_y;
    int win_w;
    int win_h;
    int win_fullscreen;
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
    EV_OVERVIEW_TOGGLE = 24,
    EV_OVERVIEW_OPEN = 25,
    EV_OVERVIEW_CLOSE = 26,
};

static const char *DEFAULT_ICON_FONT = "OpenMono Nerd 18";

static void start_hypr_watcher(Bshell *b);
static void apply_workspace_state(Bshell *b);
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

static void bsh_css_rgba(BshColor c, double a, char *out, size_t cap) {
    snprintf(out, cap, "rgba(%d,%d,%d,%.3f)", c.r, c.g, c.b, a);
}

static void build_css(Bshell *b) {
    char c_bg[8], c_surf[8], c_fg[8], c_muted[8], c_accent[8], c_afg[8], c_border[8], c_alert[8];
    snprintf(c_bg, sizeof c_bg, "#%02x%02x%02x", b->bg.r, b->bg.g, b->bg.b);
    snprintf(c_surf, sizeof c_surf, "#%02x%02x%02x", b->surface.r, b->surface.g, b->surface.b);
    snprintf(c_fg, sizeof c_fg, "#%02x%02x%02x", b->fg.r, b->fg.g, b->fg.b);
    snprintf(c_muted, sizeof c_muted, "#%02x%02x%02x", b->muted.r, b->muted.g, b->muted.b);
    snprintf(c_accent, sizeof c_accent, "#%02x%02x%02x", b->accent.r, b->accent.g, b->accent.b);
    snprintf(c_afg, sizeof c_afg, "#%02x%02x%02x", b->accent_fg.r, b->accent_fg.g, b->accent_fg.b);
    snprintf(c_border, sizeof c_border, "#%02x%02x%02x", b->border.r, b->border.g, b->border.b);
    snprintf(c_alert, sizeof c_alert, "#%02x%02x%02x", b->alert.r, b->alert.g, b->alert.b);
    char surf_soft[64], surf_tint[64], accent_soft[64], accent_tint[64], alert_soft[64], fg_soft[64], shadow_veil[64], c_date[8], c_soft[8];
    snprintf(c_date, sizeof c_date, "#%02x%02x%02x", mix_color(b->muted, b->fg, 0.38).r, mix_color(b->muted, b->fg, 0.38).g, mix_color(b->muted, b->fg, 0.38).b);
    BshColor softc = mix_color(b->fg, b->muted, 0.30);
    snprintf(c_soft, sizeof c_soft, "#%02x%02x%02x", softc.r, softc.g, softc.b);
    bsh_css_rgba(b->surface, 0.34, surf_soft, sizeof surf_soft);
    bsh_css_rgba(b->surface, 0.52, surf_tint, sizeof surf_tint);
    bsh_css_rgba(b->accent, 0.10, accent_soft, sizeof accent_soft);
    bsh_css_rgba(b->accent, 0.18, accent_tint, sizeof accent_tint);
    bsh_css_rgba(b->alert, 0.12, alert_soft, sizeof alert_soft);
    bsh_css_rgba(b->fg, 0.06, fg_soft, sizeof fg_soft);
    bsh_css_rgba(b->bg, 0.62, shadow_veil, sizeof shadow_veil);
    GString *css = g_string_new("");
    const char *home_css = getenv("HOME");
    if (home_css == NULL) home_css = "";
    char uri_normal[512], uri_hover[512], uri_active[512], uri_plate[512];
    snprintf(uri_normal, sizeof uri_normal, "file://%s/.local/share/dungeon/ws_normal.png", home_css);
    snprintf(uri_hover, sizeof uri_hover, "file://%s/.local/share/dungeon/ws_hover.png", home_css);
    snprintf(uri_active, sizeof uri_active, "file://%s/.local/share/dungeon/ws_active.png", home_css);
    snprintf(uri_plate, sizeof uri_plate, "file://%s/.local/share/dungeon/hud_plate.png", home_css);
    g_string_append(css, "window, .popup-root, .popup-bg { background-color: transparent; }\n");
    g_string_append_printf(css, ".session-bg { background-color: %s; }\n", shadow_veil);
    g_string_append(css, ".card-shell { border-radius: 0px; box-shadow: none; }\n");
    g_string_append(css, ".card { padding: 20px; background: transparent; border: none; box-shadow: none; }\n");
    append_base_font_css(css, b->font_family, b->font_size, b->fg);
    g_string_append(css, ".bar { font-family: \"OpenMono\"; font-size: 12px; }\n");
    g_string_append(css, ".bar-left, .bar-right { background: none; border: none; box-shadow: none; padding: 0; }\n");
    g_string_append_printf(css, "button { background: none; border: none; box-shadow: none; outline: none; padding: 0; margin: 0; min-height: 0; min-width: 0; color: %s; }\n", c_fg);
    g_string_append_printf(css, "button:disabled { color: %s; }\n", c_muted);
    g_string_append_printf(css, ".ws-rail { background: none; border: none; padding: 0; }\n");
    g_string_append_printf(css, ".ws-btn { min-width: 36px; min-height: 36px; padding: 0; border: none; border-radius: 0px; font-family: \"Cinzel\"; font-size: 13px; font-weight: 700; color: %s; background-color: transparent; background-image: url(\"%s\"); background-size: 36px 36px; background-repeat: no-repeat; background-position: center; box-shadow: none; }\n", c_muted, uri_normal);
    g_string_append_printf(css, ".ws-btn:hover { background-image: url(\"%s\"); color: %s; }\n", uri_hover, c_fg);
    g_string_append_printf(css, ".ws-btn.ws-occupied { color: %s; }\n", c_fg);
    g_string_append_printf(css, ".ws-btn.ws-active, .ws-btn.ws-active:hover { background-image: url(\"%s\"); color: %s; }\n", uri_active, c_fg);
    g_string_append_printf(css, ".submap { background-color: %s; color: %s; border: none; border-radius: 0px; padding: 4px 10px; font-family: \"OpenMono\"; font-size: 11px; font-weight: 700; }\n", c_accent, c_afg);
    g_string_append_printf(css, ".clock { padding: 0px 12px 2px 12px; min-height: 40px; border: none; border-radius: 0px; background: transparent; }\n");
    g_string_append_printf(css, ".clock:hover, .clock.active { background-color: transparent; }\n");
    g_string_append_printf(css, ".clock-time { font-family: \"Cinzel\"; font-size: 19px; font-weight: 700; letter-spacing: 1.1px; color: %s; }\n", c_soft);
    g_string_append_printf(css, ".clock-date { font-family: \"OpenMono\"; font-size: 11px; font-weight: 700; letter-spacing: 0.45px; color: %s; }\n", c_date);
    g_string_append_printf(css, ".status-chip { min-height: 34px; border: 1px solid rgba(%d,%d,%d,0.55); border-radius: 0px; background-color: rgba(%d,%d,%d,0.55); background-image: linear-gradient(to bottom, rgba(255,255,255,0.045), rgba(0,0,0,0.34)); box-shadow: inset 0 1px rgba(255,255,255,0.07), inset 0 -1px rgba(0,0,0,0.55); padding: 0 9px; }\n", b->border.r, b->border.g, b->border.b, b->bg.r, b->bg.g, b->bg.b);
    g_string_append_printf(css, ".vol-ctl { min-width: 146px; min-height: 34px; padding: 0; border: none; border-radius: 0px; background-color: transparent; background-image: url(\"%s\"); background-size: 146px 34px; background-repeat: no-repeat; background-position: center; box-shadow: none; }\n", uri_plate);
    g_string_append_printf(css, ".bar-icon-btn { min-width: 36px; min-height: 34px; padding: 0; border: none; border-radius: 0px; background-color: transparent; background-image: url(\"%s\"); background-size: 38px 38px; background-repeat: no-repeat; background-position: center; box-shadow: none; }\n", uri_normal);
    g_string_append_printf(css, ".bar-icon-btn:hover { background-image: url(\"%s\"); }\n", uri_hover);
    
    
    
    
    g_string_append_printf(css, ".vol-ctl .icon { color: #%02x%02x%02x; font-size: 14px; }\n", mix_color(b->accent, b->muted, 0.42).r, mix_color(b->accent, b->muted, 0.42).g, mix_color(b->accent, b->muted, 0.42).b);
    g_string_append_printf(css, ".vol-ctl-pct { font-family: \"OpenMono\"; font-size: 13px; font-weight: 700; letter-spacing: 0.1px; color: %s; }\n", c_soft);
    
    
    g_string_append_printf(css, ".status-chip { padding: 0 8px; }\n");
    g_string_append_printf(css, ".battery { color: %s; font-family: \"OpenMono\"; font-size: 13px; font-weight: 700; }\n", c_soft);
    g_string_append_printf(css, ".bar-icon-btn { min-width: 30px; padding: 0; }\n");
    g_string_append_printf(css, ".bar-icon { font-family: \"OpenMono Nerd\"; font-size: 17px; color: #%02x%02x%02x; }\n", mix_color(b->accent, b->muted, 0.48).r, mix_color(b->accent, b->muted, 0.48).g, mix_color(b->accent, b->muted, 0.48).b);
    g_string_append_printf(css, ".icon { font-family: \"OpenMono Nerd\"; font-size: 15px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".slash { font-family: \"Anton\"; font-size: 17px; color: %s; }\n", c_accent);
    g_string_append_printf(css, ".muted { color: %s; }\n", c_muted);
    g_string_append_printf(css, ".small { font-size: 11px; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".tiny { font-size: 10px; color: %s; font-weight: 700; letter-spacing: 0.4px; }\n", c_muted);
    g_string_append_printf(css, ".fact-value { font-size: 14px; font-weight: 700; color: %s; }\n", c_fg);
    g_string_append(css, ".kinky { font-family: \"OpenMono Kinky\"; }\n.mono { font-family: \"OpenMono\"; }\n.bold { font-weight: 700; }\n");
    g_string_append_printf(css, ".cal-date { color: %s; }\n", c_fg);
    g_string_append_printf(css, ".agenda-box { background-color: %s; border: none; border-radius: 0px; padding: 12px 14px; }\n", surf_soft);
    g_string_append_printf(css, ".agenda-icon { font-family: \"OpenMono Nerd\"; font-size: 18px; color: %s; }\n", c_accent);
    g_string_append_printf(css, ".agenda-kicker { font-size: 10px; font-weight: 700; letter-spacing: 0.9px; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".agenda-meta { font-family: \"TX-02\"; font-size: 11px; font-weight: 600; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".agenda-title { font-family: \"Anton\"; font-size: 17px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".agenda-title.agenda-now { color: %s; }\n", c_accent);
    g_string_append_printf(css, ".weather-box { background-color: %s; border: none; border-radius: 0px; padding: 14px; }\n", surf_soft);
    g_string_append_printf(css, ".facts { background: none; border: none; padding: 10px 0 0 0; }\n");
    g_string_append_printf(css, ".weather-icon { font-family: \"OpenMono Nerd\"; font-size: 38px; color: %s; }\n", c_accent);
    g_string_append_printf(css, ".weather-temp { font-family: \"Anton\"; font-size: 34px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".weather-desc { font-family: \"OpenMono Kinky\"; font-size: 13px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".weather-hl { font-size: 10px; font-weight: 700; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".cal-month { font-family: \"Cinzel\"; font-size: 21px; letter-spacing: 1.0px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".cal-nav { min-width: 34px; min-height: 34px; border: none; border-radius: 0px; background: transparent; font-family: \"OpenMono\"; font-size: 16px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".cal-nav:hover { background-color: %s; }\n", accent_soft);
    g_string_append_printf(css, ".cal-head { font-size: 10px; font-weight: 700; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".cal-day { min-width: 44px; min-height: 36px; font-size: 14px; font-weight: 600; color: %s; border-radius: 0px; }\n", c_fg);
    g_string_append_printf(css, ".cal-weekend { color: %s; }\n", c_muted);
    g_string_append_printf(css, ".cal-today { background-color: %s; color: %s; border-radius: 0px; font-family: \"Anton\"; font-size: 17px; }\n", c_accent, c_afg);
    g_string_append_printf(css, ".icon-btn { min-width: 34px; min-height: 34px; border: none; border-radius: 0px; background: transparent; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".icon-btn:hover { background-color: %s; }\n", accent_soft);
    g_string_append_printf(css, ".tile { min-height: 72px; padding: 12px 14px; border: none; border-radius: 0px; background-color: %s; color: %s; }\n", surf_soft, c_fg);
    g_string_append_printf(css, ".tile:hover { background-color: %s; }\n", accent_soft);
    g_string_append_printf(css, ".tile.tile-on { background-color: %s; }\n", accent_soft);
    g_string_append_printf(css, ".tile.tile-alert { background-color: %s; }\n", alert_soft);
    g_string_append_printf(css, ".tile-title { font-size: 10px; font-weight: 700; letter-spacing: 0.8px; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".tile-value { font-size: 13px; font-weight: 600; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".vol-value { font-family: \"Anton\"; font-size: 32px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".vol-icon { font-family: \"OpenMono Nerd\"; font-size: 20px; min-width: 22px; color: %s; }\n", c_accent);
    g_string_append_printf(css, ".row { background-color: %s; border: none; border-radius: 0px; padding: 12px 14px; }\n", surf_soft);
    g_string_append_printf(css, ".row-icon-wrap { background-color: %s; border: none; border-radius: 0px; min-width: 36px; min-height: 36px; }\n", accent_soft);
    g_string_append_printf(css, ".row-icon { font-family: \"OpenMono Nerd\"; font-size: 17px; color: %s; }\n", c_accent);
    g_string_append_printf(css, ".separator { background-color: %s; min-height: 1px; }\n", surf_tint);
    g_string_append_printf(css, "switch { background-color: %s; border-radius: 0px; min-width: 36px; min-height: 20px; border: none; }\n", surf_tint);
    g_string_append_printf(css, "switch:checked { background-color: %s; }\n", c_accent);
    g_string_append_printf(css, "switch slider { min-width: 14px; min-height: 14px; border-radius: 0px; background-color: %s; }\n", c_fg);
    g_string_append_printf(css, "switch:checked slider { background-color: %s; }\n", c_afg);
    g_string_append_printf(css, "scale { min-height: 22px; }\n");
    g_string_append_printf(css, "scale trough { background-color: %s; min-height: 6px; border: none; border-radius: 0px; }\n", surf_tint);
    g_string_append_printf(css, "scale highlight { background-color: %s; min-height: 6px; border-radius: 0px; }\n", c_accent);
    g_string_append_printf(css, "scale slider { min-width: 16px; min-height: 16px; border-radius: 0px; background-color: %s; border: none; }\n", c_fg);
    g_string_append_printf(css, ".deck-header { font-family: \"Cinzel\"; font-size: 21px; letter-spacing: 1.0px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".deck-close { min-width: 32px; min-height: 32px; border: none; border-radius: 0px; background: transparent; font-family: \"OpenMono\"; font-size: 16px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".deck-close:hover { background-color: %s; }\n", surf_soft);
    g_string_append_printf(css, ".tabs { background-color: %s; border: none; border-radius: 0px; padding: 3px; }\n", surf_soft);
    g_string_append_printf(css, ".tab { min-height: 26px; padding: 4px 11px; border: none; border-radius: 0px; font-family: \"OpenMono\"; font-size: 11px; font-weight: 600; color: %s; background: transparent; }\n", c_muted);
    g_string_append_printf(css, ".tab:hover { color: %s; background-color: %s; }\n", c_fg, fg_soft);
    g_string_append_printf(css, ".tab.tab-active, .tab.tab-active:hover { background-color: %s; color: %s; }\n", accent_tint, c_fg);
    g_string_append_printf(css, ".mini-stat { background-color: %s; border: none; border-radius: 0px; padding: 10px 11px; }\n", surf_soft);
    g_string_append_printf(css, ".mini-label { font-size: 10px; font-weight: 700; letter-spacing: 0.8px; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".mini-value { font-family: \"Anton\"; font-size: 22px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".sess-title { font-family: \"Cinzel\"; font-size: 26px; letter-spacing: 1.4px; color: %s; }\n", c_fg);
    g_string_append_printf(css, ".sess-sub { font-family: \"OpenMono\"; font-size: 12px; color: %s; }\n", c_muted);
    g_string_append_printf(css, ".sess { min-width: 112px; min-height: 118px; border: none; border-radius: 0px; background-color: %s; color: %s; }\n", surf_soft, c_fg);
    g_string_append_printf(css, ".sess:hover { background-color: %s; }\n", accent_soft);
    g_string_append_printf(css, ".sess.armed, .sess.armed:hover { background-color: %s; color: #ffffff; }\n", c_alert);
    g_string_append_printf(css, ".sess-icon { font-family: \"OpenMono Nerd\"; font-size: 30px; color: inherit; }\n");
    g_string_append_printf(css, ".sess-label { font-size: 12px; font-weight: 700; color: inherit; }\n");
    g_string_append_printf(css, ".alert-icon { color: %s; }\n", c_alert);
    g_string_append_printf(css, ".clock-time.feedback, .clock-date.feedback { color: %s; }\n", c_accent);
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
    if (r <= 0.01) {
        cairo_rectangle(cr, x, y, w, h);
        return;
    }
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

static unsigned int bsh_noise_u32(unsigned int x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

static void bsh_stone_texture(cairo_t *cr, double x, double y, double w, double h, unsigned int seed, double strength, int dark) {
    if (w <= 2.0 || h <= 2.0 || strength <= 0.0) return;
    cairo_save(cr);
    cairo_rectangle(cr, x, y, w, h);
    cairo_clip(cr);
    int specks = (int)(w * h / 360.0);
    if (specks > 1600) specks = 1600;
    if (specks < 40) specks = 40;
    for (int i = 0; i < specks; i++) {
        unsigned int n1 = bsh_noise_u32(seed + (unsigned int)i * 2654435761u);
        unsigned int n2 = bsh_noise_u32(n1 ^ 0x9e3779b9u);
        double px = x + (double)(n1 & 0xffffu) / 65535.0 * w;
        double py = y + (double)(n2 & 0xffffu) / 65535.0 * h;
        unsigned int n3 = bsh_noise_u32(n2 ^ 0x85ebca6bu);
        int light = (n3 & 1u) != 0u;
        double a = (0.020 + 0.045 * (double)((n3 >> 8) & 255u) / 255.0) * strength;
        if (light) cairo_set_source_rgba(cr, 0.86, 0.82, 0.72, dark ? a : a * 0.55);
        else cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? a * 1.4 : a * 0.6);
        double sz = ((n3 >> 16) & 3u) == 0u ? 2.0 : 1.0;
        cairo_rectangle(cr, px, py, sz, sz);
        cairo_fill(cr);
    }
    int marks = 16 + (int)(w / 190.0);
    if (marks > 80) marks = 80;
    cairo_set_line_width(cr, 1.0);
    for (int i = 0; i < marks; i++) {
        unsigned int n1 = bsh_noise_u32(seed ^ ((unsigned int)i * 2246822519u) ^ 0x51ed27u);
        unsigned int n2 = bsh_noise_u32(n1 + 0x27d4eb2fu);
        unsigned int n3 = bsh_noise_u32(n2 + 0x165667b1u);
        double px = x + (double)(n1 & 0xffffu) / 65535.0 * w;
        double py = y + (double)(n2 & 0xffffu) / 65535.0 * h;
        double len = 5.0 + (double)((n3 & 0xffu) / 255.0) * 26.0;
        double tilt = ((int)((n3 >> 8) & 7u) - 3) * 0.18;
        int light = ((n3 >> 12) & 1u) != 0u;
        double a = (0.028 + 0.045 * (double)((n3 >> 16) & 31u) / 31.0) * strength;
        if (light) cairo_set_source_rgba(cr, 0.86, 0.82, 0.72, dark ? a : a * 0.5);
        else cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? a * 1.5 : a * 0.55);
        cairo_move_to(cr, px, py);
        cairo_line_to(cr, px + len, py + tilt * len);
        cairo_stroke(cr);
    }
    cairo_restore(cr);
}

static int bsh_is_dark(Bshell *b) {
    return ((b->bg.r * 299 + b->bg.g * 587 + b->bg.b * 114) < 128000);
}

static void bsh_stone_image(cairo_t *cr, Bshell *b, double x, double y, double w, double h, double tile, double alpha, int dark) {
    if (b == NULL || b->stone_surface == NULL || w <= 1.0 || h <= 1.0 || alpha <= 0.0) return;
    int sw = cairo_image_surface_get_width(b->stone_surface);
    int sh = cairo_image_surface_get_height(b->stone_surface);
    if (sw <= 0 || sh <= 0) return;
    cairo_save(cr);
    cairo_rectangle(cr, x, y, w, h);
    cairo_clip(cr);
    cairo_pattern_t *pat = cairo_pattern_create_for_surface(b->stone_surface);
    cairo_pattern_set_extend(pat, CAIRO_EXTEND_REFLECT);
    cairo_pattern_set_filter(pat, CAIRO_FILTER_GOOD);
    cairo_matrix_t mat;
    double sx = (double)sw / (tile > 8.0 ? tile : 240.0);
    double sy = (double)sh / (tile > 8.0 ? tile : 240.0);
    cairo_matrix_init(&mat, sx, 0.0, 0.0, sy, -x * sx, -y * sy);
    cairo_pattern_set_matrix(pat, &mat);
    cairo_set_operator(cr, CAIRO_OPERATOR_OVERLAY);
    cairo_set_source(cr, pat);
    cairo_paint_with_alpha(cr, alpha * (dark ? 1.0 : 0.72));
    cairo_set_operator(cr, CAIRO_OPERATOR_OVER);
    cairo_pattern_destroy(pat);
    cairo_restore(cr);
}

static void bsh_load_assets(Bshell *b) {
    const char *home = getenv("HOME");
    if (b == NULL || home == NULL) return;
    char path[512];
    snprintf(path, sizeof path, "%s/.local/share/dungeon/stone_tile.png", home);
    cairo_surface_t *st = cairo_image_surface_create_from_png(path);
    if (st != NULL && cairo_surface_status(st) == CAIRO_STATUS_SUCCESS) {
        b->stone_surface = st;
    } else if (st != NULL) {
        cairo_surface_destroy(st);
    }
    snprintf(path, sizeof path, "%s/.local/share/dungeon/emblem.png", home);
    cairo_surface_t *em = cairo_image_surface_create_from_png(path);
    if (em != NULL && cairo_surface_status(em) == CAIRO_STATUS_SUCCESS) {
        b->emblem_surface = em;
    } else if (em != NULL) {
        cairo_surface_destroy(em);
    }
    snprintf(path, sizeof path, "%s/.local/share/dungeon/hud_bar.png", home);
    cairo_surface_t *hb = cairo_image_surface_create_from_png(path);
    if (hb != NULL && cairo_surface_status(hb) == CAIRO_STATUS_SUCCESS) {
        b->bar_surface = hb;
    } else if (hb != NULL) {
        cairo_surface_destroy(hb);
    }
}

static void draw_emblem_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL || b->emblem_surface == NULL || width < 2 || height < 2) return;
    int sw = cairo_image_surface_get_width(b->emblem_surface);
    int sh = cairo_image_surface_get_height(b->emblem_surface);
    if (sw <= 0 || sh <= 0) return;
    double size = (double)(width < height ? width : height);
    double scale = size / (double)(sw > sh ? sw : sh);
    cairo_save(cr);
    cairo_translate(cr, ((double)width - (double)sw * scale) * 0.5, ((double)height - (double)sh * scale) * 0.5);
    cairo_scale(cr, scale, scale);
    cairo_set_source_surface(cr, b->emblem_surface, 0.0, 0.0);
    cairo_paint(cr);
    cairo_restore(cr);
}

static GtkWidget *make_emblem(Bshell *b, int px) {
    GtkWidget *a = gtk_drawing_area_new();
    gtk_widget_set_size_request(a, px, px);
    gtk_widget_set_valign(a, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(a, GTK_ALIGN_CENTER);
    gtk_widget_set_can_target(a, FALSE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(a), draw_emblem_cb, b, NULL);
    return a;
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
    cairo_set_line_width(cr, 3.4);
    cairo_set_source_rgba(cr, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, alpha * on * 0.18);
    cairo_stroke_preserve(cr);
    BshColor stroke = mix_color(b->accent, b->fg, 0.22);
    cairo_set_line_width(cr, 1.0);
    cairo_set_source_rgba(cr, stroke.r / 255.0, stroke.g / 255.0, stroke.b / 255.0, alpha * on);
    cairo_stroke(cr);
}

static void bsh_ink_wave(Bshell *b, cairo_t *cr, double x, double y, double w, double amp, double phase, double alpha) {
    int steps = (int)(w / 9.0);
    if (steps < 20) steps = 20;
    if (steps > 180) steps = 180;
    BshColor col = mix_color(b->accent, b->fg, 0.28);
    double on = b->attune_on ? 1.0 : 0.35;
    for (int pass = 0; pass < 2; pass++) {
        cairo_new_path(cr);
        for (int i = 0; i <= steps; i++) {
            double u = (double)i / (double)steps;
            double px = x + u * w;
            double cycles = w / 68.0;
            double py = y
                + sin(u * cycles + phase) * amp
                + sin(u * cycles * 2.15 - phase * 0.7 + 1.1) * amp * 0.32;
            if (i == 0) cairo_move_to(cr, px, py);
            else cairo_line_to(cr, px, py);
        }
        if (pass == 0) {
            cairo_set_line_width(cr, 3.6);
            cairo_set_source_rgba(cr, col.r / 255.0, col.g / 255.0, col.b / 255.0, alpha * on * 0.16);
        } else {
            cairo_set_line_width(cr, 1.0);
            cairo_set_source_rgba(cr, col.r / 255.0, col.g / 255.0, col.b / 255.0, alpha * on);
        }
        cairo_stroke(cr);
    }
}

static double bsh_smoothstep(double e0, double e1, double x) {
    if (e1 <= e0) return x >= e1 ? 1.0 : 0.0;
    double t = (x - e0) / (e1 - e0);
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    return t * t * (3.0 - 2.0 * t);
}

static double bsh_clamp01(double v) {
    if (!isfinite(v)) return 0.0;
    if (v < 0.0) return 0.0;
    if (v > 1.0) return 1.0;
    return v;
}

static int bsh_parse_hhmm(const unsigned char *s, size_t len) {
    if (s == NULL || len < 5u || s[2] != ':') return -1;
    if (s[0] < '0' || s[0] > '9' || s[1] < '0' || s[1] > '9' || s[3] < '0' || s[3] > '9' || s[4] < '0' || s[4] > '9') return -1;
    int h = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    if (h > 23 || m > 59) return -1;
    return h * 60 + m;
}

static double bsh_ease_out(double t) {
    t = bsh_clamp01(t);
    double u = 1.0 - t;
    return 1.0 - u * u * u;
}

static double bsh_ease_in_out(double t) {
    t = bsh_clamp01(t);
    return t < 0.5 ? 4.0 * t * t * t : 1.0 - pow(-2.0 * t + 2.0, 3.0) / 2.0;
}

static int bsh_color_diff(BshColor a, BshColor b) {
    int d = abs(a.r - b.r);
    int dg = abs(a.g - b.g);
    int db = abs(a.b - b.b);
    if (dg > d) d = dg;
    if (db > d) d = db;
    return d;
}

static double bsh_rim_curve(Bshell *b) {
    if (b == NULL || b->rim_pulse <= 0.0) return 0.0;
    double elapsed = (double)g_get_monotonic_time() / 1000000.0 - b->rim_pulse_at;
    if (elapsed < 0.0) elapsed = 0.0;
    if (elapsed > 3.4) return 0.0;
    double atk = 1.0 - exp(-elapsed * 9.0);
    double rel = exp(-elapsed * 1.45);
    return b->rim_pulse * atk * rel;
}

static void bsh_trigger_pulse(Bshell *b, double strength, int ok) {
    if (b == NULL) return;
    if (!isfinite(strength)) strength = 0.4;
    if (strength < 0.0) strength = 0.0;
    if (strength > 1.0) strength = 1.0;
    if (strength < 0.12) return;
    b->rim_pulse = strength;
    b->rim_pulse_at = (double)g_get_monotonic_time() / 1000000.0;
    b->rim_pulse_ok = ok ? 1 : 0;
    if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
}

static void bsh_queue_surfaces(Bshell *b) {
    if (b == NULL) return;
    if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
    for (int i = 0; i < b->card_bg_count; i++) {
        if (b->card_bgs[i] != NULL) gtk_widget_queue_draw(b->card_bgs[i]);
    }
}

static double bsh_focus_target(Bshell *b) {
    if (b == NULL) return 0.0;
    double t = 0.0;
    if (strstr(b->context, "deep-work") != NULL) t = 0.88;
    else if (strstr(b->context, "build") != NULL) t = 0.46;
    else if (strstr(b->context, "listening") != NULL) t = 0.28;
    else if (strstr(b->context, "night") != NULL) t = 0.42;
    if (strcmp(b->mood, "low") == 0) t += 0.18;
    double il = bsh_clamp01(b->scene_idle) * 0.55;
    if (il > t) t = il;
    return bsh_clamp01(t);
}

static void bsh_apply_focus_opacity(Bshell *b) {
    if (b == NULL) return;
    double dim = bsh_clamp01(b->focus_dim);
    double non = 1.0 - 0.42 * dim;
    double ess = 1.0 - 0.10 * dim;
    if (b->vol_ctl != NULL) gtk_widget_set_opacity(b->vol_ctl, (float)non);
    if (b->ts_indicator != NULL) gtk_widget_set_opacity(b->ts_indicator, (float)non);
    if (b->media_chip != NULL) gtk_widget_set_opacity(b->media_chip, (float)non);
    if (b->battery_box != NULL) gtk_widget_set_opacity(b->battery_box, (float)non);
    if (b->submap_pill != NULL) gtk_widget_set_opacity(b->submap_pill, (float)non);
    if (b->bar_weather_btn != NULL) gtk_widget_set_opacity(b->bar_weather_btn, (float)(1.0 - 0.22 * dim));
    if (b->session_btn != NULL) gtk_widget_set_opacity(b->session_btn, (float)(1.0 - 0.28 * dim));
    if (b->ws_rail != NULL) gtk_widget_set_opacity(b->ws_rail, (float)(1.0 - 0.04 * dim));
    if (b->clock_btn != NULL) gtk_widget_set_opacity(b->clock_btn, (float)(1.0 - 0.05 * dim));
    b->focus_applied = b->focus_dim;
}

static void bsh_apply_atmosphere(Bshell *b, int rebuild_css) {
    if (b == NULL) return;
    BshColor bg = b->base_bg;
    BshColor fg = b->base_fg;
    BshColor muted = b->base_muted;
    BshColor accent = b->base_accent;
    BshColor surface = b->base_surface;
    BshColor border = b->base_border;
    BshColor pill_idle = b->base_pill_idle_text;
    time_t now = time(NULL);
    struct tm tmv;
    localtime_r(&now, &tmv);
    double hour = (double)tmv.tm_hour + (double)tmv.tm_min / 60.0 + (double)tmv.tm_sec / 3600.0;
    double now_min = hour * 60.0;
    int sunrise = b->atmo_have_sun ? b->sunrise_min : 390;
    int sunset = b->atmo_have_sun ? b->sunset_min : 1230;
    double elapsed;
    if (now_min >= (double)sunset) elapsed = now_min - (double)sunset;
    else if (now_min < (double)sunrise) elapsed = (double)(1440 - sunset) + now_min;
    else elapsed = -999.0;
    double warm = bsh_smoothstep(-20.0, 85.0, elapsed);
    if (now_min < (double)sunrise + 70.0) warm *= (1.0 - bsh_smoothstep((double)sunrise - 15.0, (double)sunrise + 55.0, now_min));
    warm = bsh_clamp01(warm);
    double dawn = bsh_smoothstep((double)sunrise - 50.0, (double)sunrise + 5.0, now_min)
        * (1.0 - bsh_smoothstep((double)sunrise + 25.0, (double)sunrise + 125.0, now_min));
    double night = bsh_smoothstep((double)sunset + 75.0, (double)sunset + 170.0, now_min);
    if (now_min < (double)sunrise - 45.0) night = 1.0;
    night = bsh_clamp01(night);
    BshColor warm_tint = { 255, 178, 122 };
    BshColor cool_tint = { 150, 190, 255 };
    if (warm > 0.001) {
        accent = mix_color(accent, warm_tint, 0.11 * warm);
        bg = mix_color(bg, warm_tint, 0.055 * warm);
        surface = mix_color(surface, warm_tint, 0.045 * warm);
        border = mix_color(border, warm_tint, 0.055 * warm);
        fg = mix_color(fg, bg, 0.030 * warm);
        muted = mix_color(muted, bg, 0.025 * warm);
        pill_idle = mix_color(pill_idle, bg, 0.04 * warm);
    }
    if (dawn > 0.001) {
        accent = mix_color(accent, cool_tint, 0.13 * dawn);
        surface = mix_color(surface, cool_tint, 0.030 * dawn);
    }
    if (night > 0.001) {
        accent = mix_color(accent, cool_tint, 0.075 * night);
        surface = mix_color(surface, (BshColor){ 120, 140, 195 }, 0.035 * night);
        fg = mix_color(fg, bg, 0.025 * night);
    }
    BshColor wt = { 0, 0, 0 };
    double wamt = 0.0;
    switch (b->wx_pattern) {
        case 1: wt = (BshColor){ 255, 244, 224 }; wamt = 0.030; break;
        case 2: wt = (BshColor){ 175, 188, 208 }; wamt = 0.045; break;
        case 3: wt = (BshColor){ 148, 160, 180 }; wamt = 0.070; break;
        case 4: wt = (BshColor){ 190, 196, 204 }; wamt = 0.050; break;
        case 5: wt = (BshColor){ 135, 170, 205 }; wamt = 0.070; break;
        case 6: wt = (BshColor){ 115, 150, 195 }; wamt = 0.095; break;
        case 7: wt = (BshColor){ 98, 132, 180 }; wamt = 0.120; break;
        case 8: wt = (BshColor){ 215, 228, 242 }; wamt = 0.080; break;
        case 9: wt = (BshColor){ 228, 238, 250 }; wamt = 0.100; break;
        case 10: wt = (BshColor){ 120, 118, 170 }; wamt = 0.125; break;
        default: break;
    }
    if (wamt > 0.0) {
        bg = mix_color(bg, wt, wamt * 0.55);
        surface = mix_color(surface, wt, wamt * 0.90);
        border = mix_color(border, wt, wamt * 0.65);
        muted = mix_color(muted, wt, wamt * 0.25);
    }
    BshColor bar_fill = mix_color(bg, fg, 0.05);
    int changed = bsh_color_diff(b->bg, bg) > 1 || bsh_color_diff(b->fg, fg) > 1
        || bsh_color_diff(b->muted, muted) > 1 || bsh_color_diff(b->accent, accent) > 1
        || bsh_color_diff(b->surface, surface) > 1 || bsh_color_diff(b->border, border) > 1
        || bsh_color_diff(b->pill_idle_text, pill_idle) > 1;
    if (!changed && !rebuild_css) return;
    b->bg = bg;
    b->fg = fg;
    b->muted = muted;
    b->accent = accent;
    b->surface = surface;
    b->border = border;
    b->pill_idle_text = pill_idle;
    b->bar_fill = bar_fill;
    if (rebuild_css && b->css != NULL) build_css(b);
    bsh_queue_surfaces(b);
}

static void bsh_update_focus_target(Bshell *b) {
    if (b == NULL) return;
    b->focus_target = bsh_focus_target(b);
}

static gboolean bsh_ui_tick(gpointer data) {
    Bshell *b = (Bshell *)data;
    if (b == NULL || b->destroying || b->closed) return G_SOURCE_REMOVE;
    double now = (double)g_get_monotonic_time() / 1000000.0;
    if (b->ui_last <= 0.0) b->ui_last = now;
    double dt = now - b->ui_last;
    if (dt < 0.0) dt = 0.0;
    if (dt > 0.25) dt = 0.25;
    b->ui_last = now;
    b->ui_time = now;
    bsh_update_focus_target(b);
    double kf = 1.0 - exp(-dt / 8.5);
    b->focus_dim += (b->focus_target - b->focus_dim) * kf;
    if (fabs(b->focus_dim - b->focus_applied) > 0.004) {
        bsh_apply_focus_opacity(b);
        if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
    }
    double ht = (b->pill_hover || b->deck_open || b->sess_open) ? 1.0 : 0.0;
    double old_hover = b->hover_anim;
    b->hover_anim += (ht - b->hover_anim) * (1.0 - exp(-dt / 0.16));
    if (fabs(b->hover_anim - old_hover) > 0.003 && b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
    double deck_t = b->deck_open ? 1.0 : 0.0;
    if (deck_t > b->deck_anim) {
        b->deck_anim += dt / 0.22;
        if (b->deck_anim > 1.0) b->deck_anim = 1.0;
    } else if (deck_t < b->deck_anim) {
        b->deck_anim -= dt / 0.17;
        if (b->deck_anim < 0.0) b->deck_anim = 0.0;
    }
    if (b->deck_window != NULL) {
        double e = bsh_ease_out(b->deck_anim);
        gtk_widget_set_opacity(b->deck_window, (float)e);
        if (b->deck_wrap != NULL) {
            int mt = b->height + 4 + (int)(10.0 * e);
            gtk_widget_set_margin_top(b->deck_wrap, mt);
        }
        if (b->deck_anim <= 0.001 && !b->deck_open && gtk_widget_get_visible(b->deck_window)) {
            gtk_widget_set_visible(b->deck_window, FALSE);
        }
    }
    double sess_t = b->sess_open ? 1.0 : 0.0;
    if (sess_t > b->sess_anim) {
        b->sess_anim += dt / 0.24;
        if (b->sess_anim > 1.0) b->sess_anim = 1.0;
    } else if (sess_t < b->sess_anim) {
        b->sess_anim -= dt / 0.19;
        if (b->sess_anim < 0.0) b->sess_anim = 0.0;
    }
    if (b->sess_window != NULL) {
        double e = bsh_ease_in_out(b->sess_anim);
        gtk_widget_set_opacity(b->sess_window, (float)e);
        if (b->sess_anim <= 0.001 && !b->sess_open && gtk_widget_get_visible(b->sess_window)) {
            gtk_widget_set_visible(b->sess_window, FALSE);
        }
    }
    if (b->rim_pulse > 0.0) {
        double elapsed = now - b->rim_pulse_at;
        if (elapsed > 3.4) {
            b->rim_pulse = 0.0;
            if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
        } else if (b->bar_bg != NULL) {
            gtk_widget_queue_draw(b->bar_bg);
        }
    }
    if (b->atmo_refresh_at <= 0.0) b->atmo_refresh_at = now + 12.0;
    if (now >= b->atmo_refresh_at) {
        bsh_apply_atmosphere(b, 1);
        b->atmo_refresh_at = now + 12.0;
    }
    return G_SOURCE_CONTINUE;
}

static void draw_glass_island(Bshell *b, cairo_t *cr, double x, double y, double w, double h, double t, unsigned int seed, int variant) {
    (void)t; (void)variant;
    if (w <= 4.0 || h <= 4.0) return;
    int dark = bsh_is_dark(b);
    double radius = h * 0.5;
    double focus = bsh_clamp01(b->focus_dim);
    double hover = bsh_clamp01(b->hover_anim);
    double hi = 0.90 + 0.10 * hover;
    for (int k = 3; k >= 1; k--) {
        double grow = (double)k * 1.5;
        rounded_rect(cr, x - grow, y + grow * 0.65, w + grow * 2.0, h + grow, radius + grow);
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, (dark ? 0.045 : 0.024) * hi);
        cairo_fill(cr);
    }
    BshColor top = mix_color(b->surface, b->fg, 0.065 + 0.030 * hover);
    top = mix_color(top, b->accent, 0.035);
    BshColor mid = mix_color(b->surface, b->bg, 0.22);
    BshColor bot = mix_color(b->surface, b->bg, 0.44);
    double alpha = (dark ? 0.86 : 0.92) * (1.0 - 0.10 * focus);
    rounded_rect(cr, x, y, w, h, radius);
    cairo_pattern_t *body = cairo_pattern_create_linear(x, y, x, y + h);
    cairo_pattern_add_color_stop_rgba(body, 0.0, top.r / 255.0, top.g / 255.0, top.b / 255.0, alpha);
    cairo_pattern_add_color_stop_rgba(body, 0.55, mid.r / 255.0, mid.g / 255.0, mid.b / 255.0, alpha * 0.97);
    cairo_pattern_add_color_stop_rgba(body, 1.0, bot.r / 255.0, bot.g / 255.0, bot.b / 255.0, alpha * 0.94);
    cairo_set_source(cr, body);
    cairo_fill(cr);
    cairo_pattern_destroy(body);
    cairo_save(cr);
    rounded_rect(cr, x, y, w, h, radius);
    cairo_clip(cr);
    cairo_pattern_t *wash = cairo_pattern_create_linear(x, y, x + w, y + h);
    cairo_pattern_add_color_stop_rgba(wash, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.130 * hi * (1.0 - 0.30 * focus));
    cairo_pattern_add_color_stop_rgba(wash, 0.46, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.026 * hi);
    cairo_pattern_add_color_stop_rgba(wash, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, wash);
    cairo_paint(cr);
    cairo_pattern_destroy(wash);
    cairo_pattern_t *band = cairo_pattern_create_linear(0.0, y, 0.0, y + h * 0.48);
    cairo_pattern_add_color_stop_rgba(band, 0.0, 1.0, 1.0, 1.0, dark ? 0.070 : 0.16);
    cairo_pattern_add_color_stop_rgba(band, 1.0, 1.0, 1.0, 1.0, 0.0);
    cairo_set_source(cr, band);
    cairo_paint(cr);
    cairo_pattern_destroy(band);
    int count = (int)(w * h / 62.0) + 70;
    bsh_grain(cr, x, y, w, h, seed + 37u, count, dark ? 0.042 : 0.030);
    cairo_restore(cr);
    rounded_rect(cr, x + 0.75, y + 0.75, w - 1.5, h - 1.5, radius - 0.75);
    BshColor rim = mix_color(b->border, b->fg, 0.15 + 0.10 * hover);
    rim = mix_color(rim, b->accent, 0.14 + 0.16 * hover);
    cairo_set_source_rgba(cr, rim.r / 255.0, rim.g / 255.0, rim.b / 255.0, dark ? 0.58 : 0.48);
    cairo_set_line_width(cr, 1.1);
    cairo_stroke(cr);
    rounded_rect(cr, x + 1.0, y + 1.0, w - 2.0, h - 2.0, radius - 1.0);
    cairo_pattern_t *line = cairo_pattern_create_linear(x, y, x + w, y);
    cairo_pattern_add_color_stop_rgba(line, 0.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_pattern_add_color_stop_rgba(line, 0.5, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, (0.20 + 0.26 * hover) * (1.0 - 0.30 * focus));
    cairo_pattern_add_color_stop_rgba(line, 1.0, b->accent.r / 255.0, b->accent.g / 255.0, b->accent.b / 255.0, 0.0);
    cairo_set_source(cr, line);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
    cairo_pattern_destroy(line);
    double pulse = bsh_rim_curve(b);
    if (pulse > 0.001) {
        BshColor pc = b->rim_pulse_ok ? mix_color(b->accent, b->glow_sun, 0.45) : b->alert;
        for (int k = 0; k < 3; k++) {
            double grow = 1.2 + (double)k * 1.6;
            rounded_rect(cr, x - grow, y - grow, w + grow * 2.0, h + grow * 2.0, radius + grow);
            cairo_set_line_width(cr, 2.6 - 0.6 * (double)k);
            cairo_set_source_rgba(cr, pc.r / 255.0, pc.g / 255.0, pc.b / 255.0, pulse * (dark ? 0.24 : 0.17) / (double)(k + 1));
            cairo_stroke(cr);
        }
    }
}

static void draw_vol_gauge_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL || width < 8 || height < 4) return;
    double w = (double)width;
    double h = (double)height;
    int dark = bsh_is_dark(b);
    double ty = h * 0.5 - 5.0;
    double th = 10.0;
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.62 : 0.28);
    cairo_rectangle(cr, 0.5, ty, w - 1.0, th);
    cairo_fill(cr);
    int muted = b->volume_muted || b->volume_value <= 0;
    double frac = muted ? 0.0 : bsh_clamp01((double)b->volume_value / 100.0);
    if (frac > 0.001) {
        cairo_save(cr);
        cairo_rectangle(cr, 1.5, ty + 1.5, (w - 3.0) * frac, th - 3.0);
        cairo_clip(cr);
        cairo_pattern_t *fill = cairo_pattern_create_linear(0.0, ty, 0.0, ty + th);
        BshColor hi = mix_color(b->accent, b->bg, 0.18);
        BshColor lo = mix_color(b->accent, b->bg, 0.52);
        cairo_pattern_add_color_stop_rgba(fill, 0.0, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, 1.0);
        cairo_pattern_add_color_stop_rgba(fill, 1.0, lo.r / 255.0, lo.g / 255.0, lo.b / 255.0, 1.0);
        cairo_set_source(cr, fill);
        cairo_rectangle(cr, 1.5, ty + 1.5, w - 3.0, th - 3.0);
        cairo_fill(cr);
        cairo_pattern_destroy(fill);
        cairo_restore(cr);
    }
    for (int i = 1; i < 10; i++) {
        double gx = 1.5 + (w - 3.0) * ((double)i / 10.0);
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.60 : 0.35);
        cairo_rectangle(cr, gx - 0.5, ty + 1.5, 1.0, th - 3.0);
        cairo_fill(cr);
    }
    BshColor edge = mix_color(b->border, b->fg, 0.12);
    cairo_set_source_rgba(cr, edge.r / 255.0, edge.g / 255.0, edge.b / 255.0, dark ? 0.78 : 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, 0.5, ty, w - 1.0, th);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 1.0, 0.94, 0.82, dark ? 0.10 : 0.20);
    cairo_move_to(cr, 1.5, ty + 0.5);
    cairo_line_to(cr, w - 1.5, ty + 0.5);
    cairo_stroke(cr);
}

static void draw_battery_gauge_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL || width < 6 || height < 4) return;
    double w = (double)width;
    double h = (double)height;
    int dark = bsh_is_dark(b);
    double ty = h * 0.5 - 4.5;
    double th = 9.0;
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.62 : 0.28);
    cairo_rectangle(cr, 0.5, ty, w - 3.0, th);
    cairo_fill(cr);
    int lvl = b->battery_level;
    int cells = 5;
    double cellw = (w - 5.0 - (double)(cells - 1)) / (double)cells;
    for (int i = 0; i < cells; i++) {
        double cx = 1.5 + (double)i * (cellw + 1.0);
        int lit = lvl >= 0 && lvl > (i * 100) / cells;
        if (lit) {
            BshColor c = lvl <= 15 ? b->alert : b->accent;
            BshColor hi = mix_color(c, b->fg, 0.15);
            cairo_pattern_t *g = cairo_pattern_create_linear(0.0, ty, 0.0, ty + th);
            cairo_pattern_add_color_stop_rgba(g, 0.0, hi.r / 255.0, hi.g / 255.0, hi.b / 255.0, 1.0);
            cairo_pattern_add_color_stop_rgba(g, 1.0, c.r / 255.0, c.g / 255.0, c.b / 255.0, 0.85);
            cairo_set_source(cr, g);
            cairo_rectangle(cr, cx, ty + 1.5, cellw, th - 3.0);
            cairo_fill(cr);
            cairo_pattern_destroy(g);
        }
    }
    BshColor edge = mix_color(b->border, b->fg, 0.12);
    cairo_set_source_rgba(cr, edge.r / 255.0, edge.g / 255.0, edge.b / 255.0, dark ? 0.78 : 0.55);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, 0.5, ty, w - 3.0, th);
    cairo_stroke(cr);
    cairo_rectangle(cr, w - 2.5, ty + 2.5, 2.0, th - 5.0);
    cairo_fill(cr);
}

static void hud_bar_path(cairo_t *cr, double w, double h) {
    cairo_new_path(cr);
    cairo_move_to(cr, 0.0, 0.0);
    cairo_line_to(cr, w, 0.0);
    cairo_line_to(cr, w, h - 12.0);
    cairo_line_to(cr, w - 12.0, h);
    cairo_line_to(cr, 12.0, h);
    cairo_line_to(cr, 0.0, h - 12.0);
    cairo_close_path(cr);
}

static void hud_plaque_path(cairo_t *cr, double cx, double py, double half, double ph) {
    double cut = 14.0;
    cairo_new_path(cr);
    cairo_move_to(cr, cx - half + cut, py);
    cairo_line_to(cr, cx + half - cut, py);
    cairo_line_to(cr, cx + half, py + ph * 0.5);
    cairo_line_to(cr, cx + half - cut, py + ph);
    cairo_line_to(cr, cx - half + cut, py + ph);
    cairo_line_to(cr, cx - half, py + ph * 0.5);
    cairo_close_path(cr);
}

static void draw_bar_bg_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL || width < 8 || height < 8) return;
    double w = (double)width;
    double h = (double)height;
    int dark = bsh_is_dark(b);
    double hover = bsh_clamp01(b->hover_anim);
    if (b->bar_surface != NULL) {
        int sw = cairo_image_surface_get_width(b->bar_surface);
        int sh = cairo_image_surface_get_height(b->bar_surface);
        if (sw > 0 && sh > 0) {
            cairo_save(cr);
            if (sw == width && sh == height) {
                cairo_set_source_surface(cr, b->bar_surface, 0.0, 0.0);
            } else {
                cairo_scale(cr, w / (double)sw, h / (double)sh);
                cairo_set_source_surface(cr, b->bar_surface, 0.0, 0.0);
            }
            cairo_pattern_t *pat = cairo_get_source(cr);
            if (pat != NULL) cairo_pattern_set_filter(pat, CAIRO_FILTER_NEAREST);
            cairo_paint(cr);
            cairo_restore(cr);
            double pulse = bsh_rim_curve(b);
            if (pulse > 0.001) {
                BshColor pc = b->rim_pulse_ok ? b->accent : b->alert;
                cairo_set_source_rgba(cr, pc.r / 255.0, pc.g / 255.0, pc.b / 255.0, pulse * 0.72);
                cairo_set_line_width(cr, 2.0);
                cairo_move_to(cr, 12.0, h - 1.0);
                cairo_line_to(cr, w - 12.0, h - 1.0);
                cairo_stroke(cr);
            }
            return;
        }
    }
    cairo_save(cr);
    hud_bar_path(cr, w, h);
    cairo_clip(cr);
    BshColor black = { 0, 0, 0 };
    BshColor top = mix_color(b->surface, b->bg, 0.34 - 0.03 * hover);
    BshColor bot = mix_color(b->bg, black, 0.55);
    cairo_pattern_t *body = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(body, 0.0, top.r / 255.0, top.g / 255.0, top.b / 255.0, 0.978);
    cairo_pattern_add_color_stop_rgba(body, 0.52, b->bg.r / 255.0, b->bg.g / 255.0, b->bg.b / 255.0, 0.988);
    cairo_pattern_add_color_stop_rgba(body, 1.0, bot.r / 255.0, bot.g / 255.0, bot.b / 255.0, 0.992);
    cairo_set_source(cr, body);
    cairo_rectangle(cr, 0.0, 0.0, w, h);
    cairo_fill(cr);
    cairo_pattern_destroy(body);
    bsh_stone_image(cr, b, 0.0, 0.0, w, h, 300.0, 0.38, dark);
    bsh_stone_texture(cr, 0.0, 0.0, w, h, 421u, 0.46, dark);
    cairo_pattern_t *shade = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(shade, 0.0, 1.0, 0.92, 0.80, dark ? 0.070 : 0.12);
    cairo_pattern_add_color_stop_rgba(shade, 0.24, 0.0, 0.0, 0.0, 0.0);
    cairo_pattern_add_color_stop_rgba(shade, 0.72, 0.0, 0.0, 0.0, 0.0);
    cairo_pattern_add_color_stop_rgba(shade, 1.0, 0.0, 0.0, 0.0, dark ? 0.52 : 0.20);
    cairo_set_source(cr, shade);
    cairo_rectangle(cr, 0.0, 0.0, w, h);
    cairo_fill(cr);
    cairo_pattern_destroy(shade);

    BshColor iron = mix_color(b->border, b->bg, 0.35);
    BshColor bright = mix_color(b->border, b->fg, 0.22);
    BshColor bronze = mix_color(b->accent, b->border, 0.30);
    BshColor bronze_hi = mix_color(b->accent, b->fg, 0.34);
    BshColor shadow = mix_color(b->bg, black, 0.72);
    (void)iron;

    double band = 7.0;
    cairo_pattern_t *bandg = cairo_pattern_create_linear(0.0, h - band, 0.0, h);
    cairo_pattern_add_color_stop_rgba(bandg, 0.0, bright.r / 255.0, bright.g / 255.0, bright.b / 255.0, dark ? 0.20 : 0.28);
    cairo_pattern_add_color_stop_rgba(bandg, 1.0, shadow.r / 255.0, shadow.g / 255.0, shadow.b / 255.0, dark ? 0.92 : 0.75);
    cairo_set_source(cr, bandg);
    cairo_rectangle(cr, 0.0, h - band, w, band);
    cairo_fill(cr);
    cairo_pattern_destroy(bandg);
    cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.42 : 0.34);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 0.0, h - band + 0.5);
    cairo_line_to(cr, w, h - band + 0.5);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.72 : 0.35);
    cairo_rectangle(cr, 0.0, h - band + 1.5, w, 1.0);
    cairo_fill(cr);

    for (double rx = 44.0; rx < w - 20.0; rx += 58.0) {
        double cy = h - 3.5;
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.55 : 0.30);
        cairo_rectangle(cr, rx - 1.5, cy - 1.5, 4.0, 4.0);
        cairo_fill(cr);
        cairo_set_source_rgba(cr, bright.r / 255.0, bright.g / 255.0, bright.b / 255.0, dark ? 0.32 : 0.38);
        cairo_rectangle(cr, rx, cy, 1.6, 1.6);
        cairo_fill(cr);
    }
    for (double nx = 22.0; nx < w - 10.0; nx += 58.0) {
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.34 : 0.16);
        cairo_move_to(cr, nx, h - band - 3.0);
        cairo_line_to(cr, nx + 5.0, h - band);
        cairo_line_to(cr, nx + 10.0, h - band - 3.0);
        cairo_stroke(cr);
    }

    double cx = w * 0.5;
    double ph = h - 9.0;
    double py = (h - ph) * 0.5;
    double half = 126.0;
    double ymid = h * 0.5;
    BshColor plaque_top = mix_color(b->surface, b->fg, 0.05);
    BshColor plaque_bot = mix_color(b->bg, b->surface, 0.28);

    for (int dir = -1; dir <= 1; dir += 2) {
        double xin = cx + dir * (half + 5.0);
        double xout = cx + dir * (half + 62.0);
        double xmidw = cx + dir * (half + 34.0);
        cairo_set_line_width(cr, 1.0);
        cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.42 : 0.34);
        cairo_move_to(cr, cx + dir * (half + 2.0), py + 4.0);
        cairo_line_to(cr, xmidw, ymid);
        cairo_line_to(cr, cx + dir * (half + 2.0), py + ph - 4.0);
        cairo_stroke(cr);
        cairo_set_source_rgba(cr, bright.r / 255.0, bright.g / 255.0, bright.b / 255.0, dark ? 0.20 : 0.26);
        cairo_move_to(cr, cx + dir * (half + 2.0), py + 4.0);
        cairo_line_to(cr, xin + dir * 26.0, ymid - 1.0);
        cairo_stroke(cr);
        cairo_save(cr);
        cairo_move_to(cr, xin, ymid - 2.5);
        cairo_line_to(cr, xout, ymid - 2.5);
        cairo_line_to(cr, xout + dir * 8.0, ymid);
        cairo_line_to(cr, xout, ymid + 2.5);
        cairo_line_to(cr, xin, ymid + 2.5);
        cairo_close_path(cr);
        cairo_pattern_t *wing = cairo_pattern_create_linear(0.0, ymid - 3.0, 0.0, ymid + 3.0);
        cairo_pattern_add_color_stop_rgba(wing, 0.0, bright.r / 255.0, bright.g / 255.0, bright.b / 255.0, dark ? 0.26 : 0.30);
        cairo_pattern_add_color_stop_rgba(wing, 0.45, shadow.r / 255.0, shadow.g / 255.0, shadow.b / 255.0, dark ? 0.82 : 0.70);
        cairo_pattern_add_color_stop_rgba(wing, 1.0, 0.0, 0.0, 0.0, dark ? 0.72 : 0.50);
        cairo_set_source(cr, wing);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(wing);
        cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.60 : 0.50);
        cairo_stroke(cr);
        cairo_restore(cr);
        cairo_set_source_rgba(cr, bronze_hi.r / 255.0, bronze_hi.g / 255.0, bronze_hi.b / 255.0, dark ? 0.72 : 0.60);
        cairo_save(cr);
        cairo_translate(cr, xmidw, ymid);
        cairo_rotate(cr, 0.78539816);
        cairo_rectangle(cr, -2.2, -2.2, 4.4, 4.4);
        cairo_fill(cr);
        cairo_restore(cr);
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.50 : 0.25);
        cairo_rectangle(cr, xout - (dir < 0 ? 16.0 : 0.0), ymid - 1.0, 16.0, 2.0);
        cairo_fill(cr);
        cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.48 : 0.38);
        cairo_rectangle(cr, xout - (dir < 0 ? 10.0 : 0.0), ymid - 1.8, 10.0, 3.6);
        cairo_fill(cr);
    }

    cairo_save(cr);
    hud_plaque_path(cr, cx, py + 1.5, half, ph);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.62 : 0.28);
    cairo_fill(cr);
    cairo_restore(cr);
    cairo_save(cr);
    hud_plaque_path(cr, cx, py, half, ph);
    cairo_clip(cr);
    cairo_pattern_t *pl = cairo_pattern_create_linear(0.0, py, 0.0, py + ph);
    cairo_pattern_add_color_stop_rgba(pl, 0.0, plaque_top.r / 255.0, plaque_top.g / 255.0, plaque_top.b / 255.0, 0.995);
    cairo_pattern_add_color_stop_rgba(pl, 1.0, plaque_bot.r / 255.0, plaque_bot.g / 255.0, plaque_bot.b / 255.0, 0.995);
    cairo_set_source(cr, pl);
    cairo_rectangle(cr, cx - half, py, half * 2.0, ph);
    cairo_fill(cr);
    cairo_pattern_destroy(pl);
    bsh_stone_image(cr, b, cx - half, py, half * 2.0, ph, 260.0, 0.32, dark);
    BshColor glowc = mix_color(b->accent, b->fg, 0.1);
    cairo_pattern_t *pg = cairo_pattern_create_radial(cx, py + ph * 0.55, 10.0, cx, py + ph * 0.55, half * 0.95);
    cairo_pattern_add_color_stop_rgba(pg, 0.0, glowc.r / 255.0, glowc.g / 255.0, glowc.b / 255.0, dark ? 0.075 : 0.05);
    cairo_pattern_add_color_stop_rgba(pg, 1.0, glowc.r / 255.0, glowc.g / 255.0, glowc.b / 255.0, 0.0);
    cairo_set_source(cr, pg);
    cairo_paint(cr);
    cairo_pattern_destroy(pg);
    cairo_restore(cr);

    cairo_save(cr);
    hud_plaque_path(cr, cx, py, half, ph);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.78 : 0.42);
    cairo_set_line_width(cr, 3.0);
    cairo_stroke(cr);
    hud_plaque_path(cr, cx, py, half, ph);
    cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.88 : 0.72);
    cairo_set_line_width(cr, 1.4);
    cairo_stroke(cr);
    cairo_restore(cr);
    cairo_save(cr);
    hud_plaque_path(cr, cx, py + 3.5, half - 7.0, ph - 7.0);
    cairo_set_source_rgba(cr, 1.0, 0.94, 0.82, dark ? 0.12 : 0.28);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
    cairo_restore(cr);
    for (int side = -1; side <= 1; side += 2) {
        double sx = cx + side * (half - 12.0);
        double sy = ymid;
        cairo_save(cr);
        cairo_translate(cr, sx, sy);
        cairo_rotate(cr, 0.78539816);
        cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.55);
        cairo_rectangle(cr, -2.8, -2.8, 5.6, 5.6);
        cairo_fill(cr);
        cairo_set_source_rgba(cr, bronze_hi.r / 255.0, bronze_hi.g / 255.0, bronze_hi.b / 255.0, 0.92);
        cairo_rectangle(cr, -2.0, -2.0, 4.0, 4.0);
        cairo_fill(cr);
        cairo_restore(cr);
    }
    for (int side = -1; side <= 1; side += 2) {
        double px = cx + side * (half - 22.0);
        for (int row = 0; row < 2; row++) {
            double pyy = row == 0 ? py + 8.0 : py + ph - 8.0;
            cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, dark ? 0.58 : 0.30);
            cairo_arc(cr, px, pyy, 1.9, 0.0, 2.0 * BSH_PI);
            cairo_fill(cr);
            cairo_set_source_rgba(cr, bright.r / 255.0, bright.g / 255.0, bright.b / 255.0, dark ? 0.42 : 0.55);
            cairo_arc(cr, px - 0.4, pyy - 0.4, 0.9, 0.0, 2.0 * BSH_PI);
            cairo_fill(cr);
        }
    }

    double crest_cx = 30.0;
    double crest_cy = h * 0.5;
    cairo_save(cr);
    cairo_translate(cr, crest_cx, crest_cy);
    cairo_rotate(cr, 0.78539816);
    cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, 0.50);
    cairo_rectangle(cr, -14.0, -14.0, 28.0, 28.0);
    cairo_fill(cr);
    cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.55 : 0.45);
    cairo_rectangle(cr, -12.5, -12.5, 25.0, 25.0);
    cairo_fill(cr);
    cairo_set_source_rgba(cr, shadow.r / 255.0, shadow.g / 255.0, shadow.b / 255.0, dark ? 0.90 : 0.72);
    cairo_rectangle(cr, -9.5, -9.5, 19.0, 19.0);
    cairo_fill(cr);
    cairo_restore(cr);
    cairo_restore(cr);

    cairo_set_source_rgba(cr, 1.0, 0.94, 0.82, dark ? 0.085 : 0.19);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 0.0, 0.5);
    cairo_line_to(cr, w, 0.5);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, bronze.r / 255.0, bronze.g / 255.0, bronze.b / 255.0, dark ? 0.42 : 0.32);
    cairo_move_to(cr, 0.0, 1.5);
    cairo_line_to(cr, w, 1.5);
    cairo_stroke(cr);
    double pulse = bsh_rim_curve(b);
    if (pulse > 0.001) {
        BshColor pc = b->rim_pulse_ok ? b->accent : b->alert;
        cairo_set_source_rgba(cr, pc.r / 255.0, pc.g / 255.0, pc.b / 255.0, pulse * 0.72);
        cairo_set_line_width(cr, 2.0);
        cairo_move_to(cr, 12.0, h - 1.0);
        cairo_line_to(cr, w - 12.0, h - 1.0);
        cairo_stroke(cr);
    }
}

static int pill_panel_held(Bshell *b) {
    if (b == NULL) return 0;
    return b->deck_open || b->sess_open || b->overview_open;
}

static void pill_resize(Bshell *b) {
    if (b == NULL || b->pill_window == NULL) return;
    int h = b->height > 16 ? b->height : 52;
    gtk_layer_set_exclusive_zone(GTK_WINDOW(b->pill_window), h);
    gtk_window_set_default_size(GTK_WINDOW(b->pill_window), b->monitor_width > 0 ? b->monitor_width : 1920, h);
}

static void pill_show_window(Bshell *b) {
    if (b == NULL || b->pill_window == NULL) return;
    pill_resize(b);
    if (!b->pill_visible) {
        b->pill_visible = 1;
        gtk_widget_set_visible(b->pill_window, TRUE);
        gtk_window_present(GTK_WINDOW(b->pill_window));
        if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
    }
}

static void pill_hide_window(Bshell *b) {
    (void)b;
}

static void pill_cancel_timer(Bshell *b) {
    if (b == NULL) return;
    if (b->pill_timer != 0) {
        g_source_remove(b->pill_timer);
        b->pill_timer = 0;
    }
}

static void pill_schedule_hide(Bshell *b, int ms) {
    (void)ms;
    if (b == NULL) return;
    pill_cancel_timer(b);
}

static void pill_reveal(Bshell *b, int ms, int pin) {
    (void)ms;
    if (b == NULL) return;
    if (pin) b->pill_pinned = 1;
    pill_cancel_timer(b);
    pill_show_window(b);
}

static void pill_toggle_pinned(Bshell *b) {
    if (b == NULL) return;
    b->pill_pinned = 1;
    pill_show_window(b);
}

static void pill_hide_now(Bshell *b) {
    if (b == NULL) return;
    pill_show_window(b);
}

static void on_pill_enter(GtkEventControllerMotion *ctrl, double x, double y, gpointer data) {
    (void)ctrl; (void)x; (void)y;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    b->pill_hover = 1;
}

static void on_pill_leave(GtkEventControllerMotion *ctrl, gpointer data) {
    (void)ctrl;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    b->pill_hover = 0;
}

static void draw_card_bg_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL) return;
    double w = (double)width;
    double h = (double)height;
    if (w <= 2.0 || h <= 2.0) return;
    int dark = bsh_is_dark(b);
    BshColor fill = mix_color(b->bg, b->surface, 0.14);
    BshColor fill2 = mix_color(b->bg, b->surface, 0.30);
    cairo_pattern_t *body = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(body, 0.0, fill2.r / 255.0, fill2.g / 255.0, fill2.b / 255.0, dark ? 0.988 : 0.990);
    cairo_pattern_add_color_stop_rgba(body, 1.0, fill.r / 255.0, fill.g / 255.0, fill.b / 255.0, dark ? 0.992 : 0.992);
    cairo_set_source(cr, body);
    cairo_rectangle(cr, 0.5, 0.5, w - 1.0, h - 1.0);
    cairo_fill(cr);
    cairo_pattern_destroy(body);
    bsh_stone_image(cr, b, 0.5, 0.5, w - 1.0, h - 1.0, 380.0, 0.32, dark);
    bsh_stone_texture(cr, 0.5, 0.5, w - 1.0, h - 1.0, 913u, 0.30, dark);
    cairo_pattern_t *shade = cairo_pattern_create_linear(0.0, 0.0, 0.0, h);
    cairo_pattern_add_color_stop_rgba(shade, 0.0, 1.0, 0.94, 0.82, dark ? 0.030 : 0.045);
    cairo_pattern_add_color_stop_rgba(shade, 0.16, 0.0, 0.0, 0.0, 0.0);
    cairo_pattern_add_color_stop_rgba(shade, 0.84, 0.0, 0.0, 0.0, 0.0);
    cairo_pattern_add_color_stop_rgba(shade, 1.0, 0.0, 0.0, 0.0, dark ? 0.20 : 0.08);
    cairo_set_source(cr, shade);
    cairo_rectangle(cr, 0.5, 0.5, w - 1.0, h - 1.0);
    cairo_fill(cr);
    cairo_pattern_destroy(shade);
    BshColor border = mix_color(b->border, b->fg, 0.10);
    cairo_set_source_rgba(cr, border.r / 255.0, border.g / 255.0, border.b / 255.0, dark ? 0.66 : 0.50);
    cairo_set_line_width(cr, 1.0);
    cairo_rectangle(cr, 0.5, 0.5, w - 1.0, h - 1.0);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 1.0, 0.94, 0.82, dark ? 0.055 : 0.22);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 1.5, 1.5);
    cairo_line_to(cr, w - 1.5, 1.5);
    cairo_stroke(cr);
    BshColor edge = mix_color(b->accent, b->muted, 0.45);
    cairo_set_source_rgba(cr, edge.r / 255.0, edge.g / 255.0, edge.b / 255.0, dark ? 0.46 : 0.34);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, 0.5, h - 0.5);
    cairo_line_to(cr, w - 0.5, h - 0.5);
    cairo_stroke(cr);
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
    else if (strcmp(target, "shell") == 0 && strcmp(func, "reload") == 0) b->reload_requested = 1;
    else if (strcmp(target, "bar") == 0) {
        if (strcmp(func, "toggle") == 0) pill_toggle_pinned(b);
        else if (strcmp(func, "show") == 0) { b->pill_pinned = 1; pill_cancel_timer(b); pill_show_window(b); }
        else if (strcmp(func, "hide") == 0) pill_hide_now(b);
        else if (strcmp(func, "peek") == 0) pill_reveal(b, 1600, 0);
    } else if (strcmp(target, "overview") == 0) {
        if (strcmp(func, "toggle") == 0) push_event(b, EV_OVERVIEW_TOGGLE, 0);
        else if (strcmp(func, "open") == 0) push_event(b, EV_OVERVIEW_OPEN, 0);
        else if (strcmp(func, "close") == 0) push_event(b, EV_OVERVIEW_CLOSE, 0);
    } else if (strcmp(target, "workspace") == 0) {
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
        else if (strcmp(func, "calendar") == 0) push_event(b, EV_CAL_OPEN, 0);
        else if (strcmp(func, "controls") == 0) push_event(b, EV_CTL_OPEN, 0);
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

static GtkWidget *make_popup_card(Bshell *b, GtkWidget *overlay, int width, GtkAlign halign, GtkAlign valign, int margin_top, int margin_right, GtkWidget **wrap_out) {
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
    if (wrap_out != NULL) *wrap_out = wrap;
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
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(page, "deck-page");
    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_vexpand(page, TRUE);
    GtkWidget *date_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    b->cal_date_label = make_label("", "cal-date");
    gtk_widget_set_hexpand(b->cal_date_label, TRUE);
    gtk_box_append(GTK_BOX(date_row), b->cal_date_label);
    GtkWidget *refresh = make_icon_button("󰑐", "icon-btn", b, EV_WEATHER_REFRESH, 0);
    gtk_widget_set_valign(refresh, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(date_row), refresh);
    gtk_box_append(GTK_BOX(page), date_row);
    GtkWidget *abox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_add_css_class(abox, "agenda-box");
    b->agenda_box = abox;
    GtkWidget *aic = make_label("󰃭", "agenda-icon");
    gtk_widget_set_valign(aic, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(abox), aic);
    GtkWidget *acol = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_hexpand(acol, TRUE);
    gtk_widget_set_valign(acol, GTK_ALIGN_CENTER);
    GtkWidget *atop = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *akick = make_label("UP NEXT", "agenda-kicker");
    gtk_widget_set_hexpand(akick, TRUE);
    gtk_box_append(GTK_BOX(atop), akick);
    b->agenda_meta_label = make_label("", "agenda-meta");
    gtk_widget_set_valign(b->agenda_meta_label, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(atop), b->agenda_meta_label);
    gtk_box_append(GTK_BOX(acol), atop);
    b->agenda_title_label = make_label("Nothing scheduled", "agenda-title");
    gtk_label_set_ellipsize(GTK_LABEL(b->agenda_title_label), PANGO_ELLIPSIZE_END);
    gtk_box_append(GTK_BOX(acol), b->agenda_title_label);
    gtk_box_append(GTK_BOX(abox), acol);
    gtk_box_append(GTK_BOX(page), abox);
    GtkWidget *wcard = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(wcard, "weather-box");
    GtkWidget *wbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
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
    gtk_box_append(GTK_BOX(wcard), wbox);
    GtkWidget *facts = gtk_grid_new();
    gtk_widget_add_css_class(facts, "facts");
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
    gtk_box_append(GTK_BOX(wcard), facts);
    gtk_box_append(GTK_BOX(page), wcard);
    GtkWidget *csep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_add_css_class(csep, "separator");
    gtk_box_append(GTK_BOX(page), csep);
    GtkWidget *head = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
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
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_add_css_class(page, "deck-page");
    gtk_widget_set_hexpand(page, TRUE);
    gtk_widget_set_vexpand(page, TRUE);
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    b->mic_tile = make_toggle_tile(b, "󰍬", "MICROPHONE", &b->mic_icon, &b->mic_status, EV_MIC_TOGGLE, "row-icon");
    gtk_grid_attach(GTK_GRID(grid), b->mic_tile, 0, 0, 2, 1);
    b->wifi_tile = make_toggle_tile(b, "󰤨", "WI-FI", &b->wifi_icon, &b->wifi_status, EV_WIFI_TOGGLE, "row-icon");
    gtk_widget_set_visible(b->wifi_tile, FALSE);
    gtk_grid_attach(GTK_GRID(grid), b->wifi_tile, 0, 1, 2, 1);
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

static void build_deck(Bshell *b) {
    GtkWidget *overlay = NULL;
    GtkWidget *bg = NULL;
    b->deck_window = make_popup_window(b, "bshell-deck", &overlay, &bg);
    attach_backdrop(bg, b, EV_DECK_CLOSE);
    GtkWidget *card = make_popup_card(b, overlay, 420, GTK_ALIGN_CENTER, GTK_ALIGN_START, b->height + 12, 0, &b->deck_wrap);
    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(header), make_emblem(b, 24));
    b->deck_title = make_label("Calendar", "deck-header");
    gtk_widget_set_hexpand(b->deck_title, TRUE);
    gtk_widget_set_valign(b->deck_title, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(header), b->deck_title);
    GtkWidget *tabs = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
    gtk_widget_add_css_class(tabs, "tabs");
    gtk_widget_set_valign(tabs, GTK_ALIGN_CENTER);
    const char *tab_names[2] = { "Calendar", "System" };
    for (int i = 0; i < 2; i++) {
        GtkWidget *tb = gtk_button_new_with_label(tab_names[i]);
        gtk_widget_add_css_class(tb, "tab");
        gtk_widget_set_valign(tb, GTK_ALIGN_CENTER);
        attach_action(tb, b, EV_DECK_TAB, i);
        g_signal_connect(tb, "clicked", G_CALLBACK(on_button_action), NULL);
        set_pointer_cursor(tb);
        b->deck_tabs[i] = tb;
        gtk_box_append(GTK_BOX(tabs), tb);
    }
    gtk_box_append(GTK_BOX(header), tabs);
    gtk_box_append(GTK_BOX(header), make_icon_button("×", "deck-close", b, EV_DECK_CLOSE, 0));
    gtk_box_append(GTK_BOX(card), header);
    b->deck_stack = gtk_stack_new();
    gtk_stack_set_vhomogeneous(GTK_STACK(b->deck_stack), FALSE);
    gtk_stack_set_hhomogeneous(GTK_STACK(b->deck_stack), FALSE);
    gtk_widget_set_hexpand(b->deck_stack, TRUE);
    gtk_widget_set_vexpand(b->deck_stack, TRUE);
    b->cal_page = build_calendar_page(b);
    b->ctl_page = build_controls_page(b);
    gtk_stack_set_transition_type(GTK_STACK(b->deck_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    gtk_stack_set_transition_duration(GTK_STACK(b->deck_stack), 220u);
    gtk_stack_add_named(GTK_STACK(b->deck_stack), b->cal_page, "calendar");
    gtk_stack_add_named(GTK_STACK(b->deck_stack), b->ctl_page, "controls");
    gtk_stack_set_visible_child_name(GTK_STACK(b->deck_stack), "calendar");
    gtk_box_append(GTK_BOX(card), b->deck_stack);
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
    GtkWidget *card = make_popup_card(b, overlay, 680, GTK_ALIGN_CENTER, GTK_ALIGN_CENTER, 0, 0, &b->sess_wrap);
    b->sess_card = card;
    GtkWidget *thead = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_append(GTK_BOX(thead), make_emblem(b, 32));
    GtkWidget *stitle = make_label("Session", "sess-title");
    gtk_widget_set_hexpand(stitle, TRUE);
    gtk_widget_set_valign(stitle, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(thead), stitle);
    gtk_box_append(GTK_BOX(thead), make_icon_button("×", "deck-close", b, EV_SESSION_CLOSE, 0));
    gtk_box_append(GTK_BOX(card), thead);
    GtkWidget *ssub = make_label("Choose what to do next", "sess-sub");
    gtk_label_set_xalign(GTK_LABEL(ssub), 0.0f);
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
        gtk_widget_set_tooltip_text(btn, labels[i]);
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

static void update_volume_widgets(Bshell *b) {
    if (b == NULL) return;
    int volume = b->volume_value;
    int muted = b->volume_muted;
    b->updating = 1;
    if (b->vol_scale != NULL) gtk_range_set_value(GTK_RANGE(b->vol_scale), (double)volume);
    b->updating = 0;
    const char *glyph = (muted || volume <= 0) ? "󰖁" : (volume < 34 ? "󰕿" : (volume < 67 ? "󰖀" : "󰕾"));
    char pct[16];
    snprintf(pct, sizeof pct, "%d%%", volume);
    if (b->vol_icon != NULL) gtk_label_set_text(GTK_LABEL(b->vol_icon), glyph);
    if (b->vol_pct != NULL) gtk_label_set_text(GTK_LABEL(b->vol_pct), pct);
    if (b->vol_ctl_icon != NULL) gtk_label_set_text(GTK_LABEL(b->vol_ctl_icon), glyph);
    if (b->vol_ctl_pct != NULL) gtk_label_set_text(GTK_LABEL(b->vol_ctl_pct), pct);
    if (b->vol_gauge != NULL) gtk_widget_queue_draw(b->vol_gauge);
    pill_resize(b);
}

static gboolean on_volume_scroll(GtkEventControllerScroll *ctrl, double dx, double dy, gpointer data) {
    (void)ctrl;
    (void)dx;
    Bshell *b = (Bshell *)data;
    if (b == NULL || dy == 0.0) return FALSE;
    b->vol_scroll_accum += dy;
    int steps = 0;
    while (b->vol_scroll_accum <= -1.0 && steps < 8) {
        steps++;
        b->vol_scroll_accum += 1.0;
    }
    while (b->vol_scroll_accum >= 1.0 && steps > -8) {
        steps--;
        b->vol_scroll_accum -= 1.0;
    }
    if (steps == 0) return TRUE;
    int next = b->volume_value + steps * 5;
    if (next < 0) next = 0;
    if (next > 100) next = 100;
    if (next == b->volume_value && !(b->volume_muted && steps > 0)) return TRUE;
    b->volume_value = next;
    b->volume_muted = 0;
    update_volume_widgets(b);
    push_event(b, EV_VOLUME_SET, next);
    return TRUE;
}

static void draw_tailscale_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area;
    Bshell *b = (Bshell *)user_data;
    if (b == NULL) return;
    int lit = b->ts_ready && b->ts_up && b->ts_state == 1;
    BshColor col = b->muted;
    double alpha = 0.42;
    if (lit) {
        col = b->accent;
        alpha = 1.0;
    } else if (b->ts_ready && !b->ts_up) {
        col = b->alert;
        alpha = 0.90;
    }
    double cx = (double)width * 0.5;
    double cy = (double)height * 0.5;
    double gap = 5.0;
    double r = 1.65;
    cairo_set_source_rgba(cr, col.r / 255.0, col.g / 255.0, col.b / 255.0, alpha);
    for (int gy = -1; gy <= 1; gy++) {
        for (int gx = -1; gx <= 1; gx++) {
            cairo_arc(cr, cx + (double)gx * gap, cy + (double)gy * gap, r, 0.0, 2.0 * BSH_PI);
            cairo_fill(cr);
        }
    }
}

static void attach_primary_monitor(GtkWindow *win) {
    if (win == NULL) return;
    GdkDisplay *display = gdk_display_get_default();
    if (display == NULL) return;
    GListModel *mons = gdk_display_get_monitors(display);
    if (mons == NULL || g_list_model_get_n_items(mons) == 0u) return;
    GdkMonitor *mon = (GdkMonitor *)g_list_model_get_item(mons, 0);
    if (mon != NULL) {
        gtk_layer_set_monitor(win, mon);
        g_object_unref(mon);
    }
}

static void on_bar_volume_clicked(GtkButton *btn, gpointer data) {
    (void)btn;
    Bshell *b = (Bshell *)data;
    if (b == NULL) return;
    g_spawn_command_line_async("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle", NULL);
}

static void build_bar(Bshell *b) {
    b->window = gtk_window_new();
    if (b->window == NULL) return;
    b->pill_window = b->window;
    gtk_window_set_decorated(GTK_WINDOW(b->window), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(b->window), FALSE);
    gtk_layer_init_for_window(GTK_WINDOW(b->window));
    gtk_layer_set_namespace(GTK_WINDOW(b->window), "bshell-bar");
    gtk_layer_set_layer(GTK_WINDOW(b->window), GTK_LAYER_SHELL_LAYER_TOP);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);
    gtk_layer_set_exclusive_zone(GTK_WINDOW(b->window), b->height);
    gtk_layer_set_keyboard_mode(GTK_WINDOW(b->window), GTK_LAYER_SHELL_KEYBOARD_MODE_NONE);
    gtk_layer_set_margin(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_TOP, 0);
    gtk_layer_set_margin(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_LEFT, 0);
    gtk_layer_set_margin(GTK_WINDOW(b->window), GTK_LAYER_SHELL_EDGE_RIGHT, 0);
    gtk_window_set_default_size(GTK_WINDOW(b->window), b->monitor_width > 0 ? b->monitor_width : 1920, b->height);
    attach_primary_monitor(GTK_WINDOW(b->window));

    GtkWidget *left = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_add_css_class(left, "bar-left");
    gtk_widget_set_valign(left, GTK_ALIGN_CENTER);
    b->left_box = left;

    b->ws_rail = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_widget_add_css_class(b->ws_rail, "ws-rail");
    gtk_widget_set_valign(b->ws_rail, GTK_ALIGN_CENTER);
    gtk_widget_set_tooltip_text(b->ws_rail, "Workspaces — click a number to switch");
    for (int i = 1; i <= 10; i++) {
        char lbl[8];
        snprintf(lbl, sizeof lbl, "%d", i);
        GtkWidget *wb = gtk_button_new_with_label(lbl);
        gtk_widget_add_css_class(wb, "ws-btn");
        gtk_widget_set_valign(wb, GTK_ALIGN_CENTER);
        attach_action(wb, b, EV_WORKSPACE, i);
        g_signal_connect(wb, "clicked", G_CALLBACK(on_button_action), NULL);
        char tip[48];
        snprintf(tip, sizeof tip, "Switch to workspace %d", i);
        gtk_widget_set_tooltip_text(wb, tip);
        set_pointer_cursor(wb);
        b->ws_buttons[i - 1] = wb;
        gtk_box_append(GTK_BOX(b->ws_rail), wb);
    }
    GtkWidget *crest = make_emblem(b, 24);
    gtk_widget_set_margin_end(crest, 2);
    gtk_box_append(GTK_BOX(left), crest);
    gtk_box_append(GTK_BOX(left), b->ws_rail);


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

    b->clock_btn = gtk_button_new();
    GtkWidget *clock_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_valign(clock_box, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(clock_box, GTK_ALIGN_CENTER);
    b->clock_time_label = make_label("", "clock-time");
    gtk_widget_set_valign(b->clock_time_label, GTK_ALIGN_CENTER);
    gtk_label_set_xalign(GTK_LABEL(b->clock_time_label), 0.5f);
    b->clock_date_label = make_label("", "clock-date");
    gtk_widget_set_valign(b->clock_date_label, GTK_ALIGN_CENTER);
    gtk_label_set_xalign(GTK_LABEL(b->clock_date_label), 0.5f);
    gtk_box_append(GTK_BOX(clock_box), b->clock_time_label);
    gtk_box_append(GTK_BOX(clock_box), b->clock_date_label);
    gtk_widget_set_size_request(clock_box, 132, -1);
    gtk_button_set_child(GTK_BUTTON(b->clock_btn), clock_box);
    gtk_widget_add_css_class(b->clock_btn, "clock");
    gtk_widget_set_valign(b->clock_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_can_target(b->clock_btn, FALSE);

    GtkWidget *right = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_add_css_class(right, "bar-right");
    gtk_widget_set_valign(right, GTK_ALIGN_CENTER);
    b->right_cluster = right;



    b->ts_indicator = gtk_drawing_area_new();
    gtk_widget_set_size_request(b->ts_indicator, 20, 24);
    gtk_widget_set_valign(b->ts_indicator, GTK_ALIGN_CENTER);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->ts_indicator), draw_tailscale_cb, b, NULL);
    gtk_widget_set_tooltip_text(b->ts_indicator, "Tailscale status");
    gtk_widget_set_visible(b->ts_indicator, FALSE);
    gtk_box_append(GTK_BOX(right), b->ts_indicator);

    b->vol_ctl = gtk_button_new();
    gtk_widget_add_css_class(b->vol_ctl, "vol-ctl");
    gtk_widget_set_valign(b->vol_ctl, GTK_ALIGN_CENTER);
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 7);
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER);
    b->vol_ctl_icon = make_label("󰕿", "icon");
    gtk_widget_set_valign(b->vol_ctl_icon, GTK_ALIGN_CENTER);
    b->vol_ctl_pct = make_label("0%", "vol-ctl-pct");
    gtk_widget_set_valign(b->vol_ctl_pct, GTK_ALIGN_CENTER);
    gtk_box_append(GTK_BOX(vbox), b->vol_ctl_icon);
    b->vol_gauge = gtk_drawing_area_new();
    gtk_widget_set_size_request(b->vol_gauge, 46, 16);
    gtk_widget_set_valign(b->vol_gauge, GTK_ALIGN_CENTER);
    gtk_widget_set_can_target(b->vol_gauge, FALSE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->vol_gauge), draw_vol_gauge_cb, b, NULL);
    gtk_box_append(GTK_BOX(vbox), b->vol_gauge);
    gtk_box_append(GTK_BOX(vbox), b->vol_ctl_pct);
    gtk_button_set_child(GTK_BUTTON(b->vol_ctl), vbox);
    g_signal_connect(b->vol_ctl, "clicked", G_CALLBACK(on_bar_volume_clicked), b);
    GtkEventController *vscroll = gtk_event_controller_scroll_new(GTK_EVENT_CONTROLLER_SCROLL_VERTICAL);
    g_signal_connect(vscroll, "scroll", G_CALLBACK(on_volume_scroll), b);
    gtk_event_controller_set_propagation_phase(vscroll, GTK_PHASE_CAPTURE);
    gtk_widget_add_controller(b->vol_ctl, vscroll);
    gtk_widget_set_tooltip_text(b->vol_ctl, "Volume — scroll to adjust, click to mute");
    set_pointer_cursor(b->vol_ctl);
    gtk_box_append(GTK_BOX(right), b->vol_ctl);

    b->battery_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_widget_add_css_class(b->battery_box, "status-chip");
    gtk_widget_set_valign(b->battery_box, GTK_ALIGN_CENTER);
    gtk_widget_set_tooltip_text(b->battery_box, "Battery");
    GtkWidget *batt_icon = make_label("󰁹", "icon");
    gtk_widget_add_css_class(batt_icon, "battery");
    b->battery_label = make_label("", "battery");
    gtk_box_append(GTK_BOX(b->battery_box), batt_icon);
    b->battery_gauge = gtk_drawing_area_new();
    gtk_widget_set_size_request(b->battery_gauge, 32, 16);
    gtk_widget_set_valign(b->battery_gauge, GTK_ALIGN_CENTER);
    gtk_widget_set_can_target(b->battery_gauge, FALSE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->battery_gauge), draw_battery_gauge_cb, b, NULL);
    gtk_box_append(GTK_BOX(b->battery_box), b->battery_gauge);
    gtk_box_append(GTK_BOX(b->battery_box), b->battery_label);
    gtk_widget_set_visible(b->battery_box, FALSE);
    gtk_box_append(GTK_BOX(right), b->battery_box);

    b->session_btn = gtk_button_new();
    gtk_widget_add_css_class(b->session_btn, "bar-icon-btn");
    gtk_widget_set_valign(b->session_btn, GTK_ALIGN_CENTER);
    GtkWidget *sicon = make_label("󰌾", "bar-icon");
    gtk_label_set_xalign(GTK_LABEL(sicon), 0.5f);
    gtk_widget_set_valign(sicon, GTK_ALIGN_CENTER);
    gtk_button_set_child(GTK_BUTTON(b->session_btn), sicon);
    attach_action(b->session_btn, b, EV_SESSION_ACTION, 1);
    g_signal_connect(b->session_btn, "clicked", G_CALLBACK(on_button_action), NULL);
    gtk_widget_set_tooltip_text(b->session_btn, "Lock the vault");
    set_pointer_cursor(b->session_btn);
    gtk_box_append(GTK_BOX(right), b->session_btn);

    GtkWidget *root_overlay = gtk_overlay_new();
    b->root_overlay = root_overlay;
    b->bar_bg = gtk_drawing_area_new();
    gtk_widget_set_hexpand(b->bar_bg, TRUE);
    gtk_widget_set_vexpand(b->bar_bg, TRUE);
    gtk_widget_set_can_target(b->bar_bg, FALSE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(b->bar_bg), draw_bar_bg_cb, b, NULL);
    gtk_overlay_set_child(GTK_OVERLAY(root_overlay), b->bar_bg);

    gtk_widget_set_halign(left, GTK_ALIGN_START);
    gtk_widget_set_valign(left, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_start(left, 18);
    gtk_overlay_add_overlay(GTK_OVERLAY(root_overlay), left);

    gtk_widget_set_halign(b->clock_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(b->clock_btn, GTK_ALIGN_CENTER);
    gtk_overlay_add_overlay(GTK_OVERLAY(root_overlay), b->clock_btn);

    gtk_widget_set_halign(right, GTK_ALIGN_END);
    gtk_widget_set_valign(right, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_end(right, 18);
    gtk_overlay_add_overlay(GTK_OVERLAY(root_overlay), right);

    gtk_window_set_child(GTK_WINDOW(b->window), root_overlay);
    GtkEventController *motion = gtk_event_controller_motion_new();
    g_signal_connect(motion, "enter", G_CALLBACK(on_pill_enter), b);
    g_signal_connect(motion, "leave", G_CALLBACK(on_pill_leave), b);
    gtk_widget_add_controller(b->window, motion);
    g_signal_connect(b->window, "close-request", G_CALLBACK(close_request_cb), b);
    g_signal_connect(b->window, "destroy", G_CALLBACK(destroy_cb), b);
    b->pill_visible = 0;
    gtk_widget_set_visible(b->window, FALSE);
    apply_workspace_state(b);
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
    b->glow_rim = parse_hex("#cccccc", (BshColor){ 204, 204, 204 });
    b->glow_sun = parse_hex("#f9a959", (BshColor){ 249, 169, 89 });
    b->glow_bloom = parse_hex("#f9a959", (BshColor){ 249, 169, 89 });
    b->pill_idle_text = parse_hex("#9e9e9e", (BshColor){ 158, 158, 158 });
    b->base_bg = b->bg;
    b->base_fg = b->fg;
    b->base_muted = b->muted;
    b->base_accent = b->accent;
    b->base_accent_fg = b->accent_fg;
    b->base_alert = b->alert;
    b->base_surface = b->surface;
    b->base_border = b->border;
    b->base_glow_rim = b->glow_rim;
    b->base_glow_sun = b->glow_sun;
    b->base_glow_bloom = b->glow_bloom;
    b->base_pill_idle_text = b->pill_idle_text;
    b->bar_fill = mix_color(b->bg, b->fg, 0.05);
    b->sunrise_min = 390;
    b->sunset_min = 1230;
    b->atmo_have_sun = 0;
    b->focus_applied = -1.0;
    b->hover_anim = 0.0;
    b->deck_anim = 0.0;
    b->sess_anim = 0.0;
    snprintf(b->context, sizeof b->context, "%s", "general");
    snprintf(b->mood, sizeof b->mood, "%s", "auto");
    b->energy = 0.30;
    b->pulse = 0.25;
    b->seed = 17.0;
    b->attune_on = 1;
    b->left = strdup("");
    b->center = strdup("");
    b->right = strdup("");
    b->clock_date_text = strdup("");
    b->clock_time_text = strdup("");
    b->cal_date_source = strdup("");
    b->monitor_width = monitor_width_default();
    b->monitor_height = monitor_height_default();
    bsh_load_assets(b);
    {
        const char *home = getenv("HOME");
        b->site_lat = 51.465;
        b->site_lon = -0.195;
        b->have_site = 1;
        if (home != NULL) {
            char path[512];
            snprintf(path, sizeof path, "%s/.config/theme/daylight.json", home);
            FILE *f = fopen(path, "r");
            if (f != NULL) {
                char buf[1024];
                size_t n = fread(buf, 1, sizeof buf - 1, f);
                buf[n] = '\0';
                fclose(f);
                char *lat = strstr(buf, "\"lat\"");
                if (lat != NULL) {
                    char *c = strchr(lat, ':');
                    if (c != NULL) b->site_lat = strtod(c + 1, NULL);
                }
                char *lon = strstr(buf, "\"lon\"");
                if (lon != NULL) {
                    char *c = strchr(lon, ':');
                    if (c != NULL) b->site_lon = strtod(c + 1, NULL);
                }
            }
        }
    }
    bsh_apply_atmosphere(b, 0);
    add_css_provider(b);
    start_ipc_server(b);
    start_hypr_watcher(b);
    build_bar(b);
    if (0) {
        build_deck(b);
        build_session(b);
    }
    pill_show_window(b);
    bsh_apply_focus_opacity(b);
    bsh_update_focus_target(b);
    b->ui_last = 0.0;
    b->ui_timer = g_timeout_add(40u, bsh_ui_tick, b);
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
            if (strcmp(key, "bg") == 0) b->base_bg = parse_hex(val, b->base_bg);
            else if (strcmp(key, "fg") == 0) b->base_fg = parse_hex(val, b->base_fg);
            else if (strcmp(key, "muted") == 0) b->base_muted = parse_hex(val, b->base_muted);
            else if (strcmp(key, "accent") == 0) b->base_accent = parse_hex(val, b->base_accent);
            else if (strcmp(key, "accent_fg") == 0) b->base_accent_fg = parse_hex(val, b->base_accent_fg);
            else if (strcmp(key, "alert") == 0) b->base_alert = parse_hex(val, b->base_alert);
            else if (strcmp(key, "surface") == 0) b->base_surface = parse_hex(val, b->base_surface);
            else if (strcmp(key, "border") == 0) b->base_border = parse_hex(val, b->base_border);
            else if (strcmp(key, "glow_rim") == 0) b->base_glow_rim = parse_hex(val, b->base_glow_rim);
            else if (strcmp(key, "glow_sun") == 0) b->base_glow_sun = parse_hex(val, b->base_glow_sun);
            else if (strcmp(key, "glow_bloom") == 0) b->base_glow_bloom = parse_hex(val, b->base_glow_bloom);
            else if (strcmp(key, "pill_idle_text") == 0) b->base_pill_idle_text = parse_hex(val, b->base_pill_idle_text);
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
    b->accent_fg = b->base_accent_fg;
    b->alert = b->base_alert;
    b->glow_rim = b->base_glow_rim;
    b->glow_sun = b->base_glow_sun;
    b->glow_bloom = b->base_glow_bloom;
    free(b->cal_date_source);
    b->cal_date_source = strdup("");
    bsh_update_focus_target(b);
    bsh_apply_atmosphere(b, 1);
}

static void apply_workspace_state(Bshell *b) {
    if (b == NULL) return;
    int active = b->ws_active >= 1 && b->ws_active <= 10 ? b->ws_active : 0;
    for (int i = 0; i < 10; i++) {
        GtkWidget *btn = b->ws_buttons[i];
        if (btn == NULL) continue;
        set_class_flag(btn, "ws-active", i + 1 == active);
        set_class_flag(btn, "ws-occupied", b->ws_mask[i] == '1');
    }
}

void bsh_set_active_workspace(void *handle, int active) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL || active < 1 || active > 10) return;
    int changed = active != b->ws_active;
    if (changed) {
        b->ws_active = active;
        apply_workspace_state(b);
        pill_reveal(b, 1400, 0);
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
    int changed_active = active != b->ws_active;
    b->ws_active = active;
    memcpy(b->ws_mask, next_mask, 11);
    apply_workspace_state(b);
    if (changed_active) pill_reveal(b, 1400, 0);
}

void bsh_set_scene(void *handle, double tempo, double heat, double horizon, double pressure, double idle) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (!isfinite(tempo)) tempo = 1.0;
    if (!isfinite(heat)) heat = 0.0;
    if (!isfinite(horizon)) horizon = 0.0;
    if (!isfinite(pressure)) pressure = 0.0;
    if (!isfinite(idle)) idle = 0.0;
    double old_tempo = b->scene_tempo;
    double old_heat = b->scene_heat;
    b->scene_tempo = tempo;
    b->scene_heat = bsh_clamp01(heat);
    b->scene_horizon = bsh_clamp01(horizon);
    b->scene_pressure = bsh_clamp01(pressure);
    b->scene_idle = bsh_clamp01(idle);
    bsh_update_focus_target(b);
    if (fabs(b->scene_heat - old_heat) > 0.075 || fabs(b->scene_tempo - old_tempo) > 0.09) {
        bsh_trigger_pulse(b, 0.26, 1);
    }
}

void bsh_rim_pulse(void *handle, double strength, int ok) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    bsh_trigger_pulse(b, strength, ok);
}

void bsh_set_submap(void *handle, const unsigned char *submap, size_t submap_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    char *sm = dup_slice(submap, submap_len);
    if (b->submap_label != NULL) gtk_label_set_text(GTK_LABEL(b->submap_label), sm != NULL ? sm : "");
    if (b->submap_pill != NULL) gtk_widget_set_visible(b->submap_pill, (sm != NULL && sm[0] != '\0') ? TRUE : FALSE);
    pill_resize(b);
    if (sm != NULL && sm[0] != '\0') pill_reveal(b, 1600, 0);
    free(sm);
}

void bsh_set_clock(void *handle, const unsigned char *clock, size_t clock_len, const unsigned char *date_header, size_t date_header_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    char *clk = dup_slice(clock, clock_len);
    char *date_out = dup_slice(date_header, date_header_len);
    if (date_out == NULL) date_out = strdup("");
    char *dp = date_out;
    while (*dp == ' ') dp++;
    if (dp != date_out) memmove(date_out, dp, strlen(dp) + 1u);
    size_t dlen = strlen(date_out);
    while (dlen > 0 && date_out[dlen - 1] == ' ') date_out[--dlen] = '\0';
    char *time_out = strdup("");
    if (clk != NULL && clk[0] != '\0') {
        char *last = strrchr(clk, ' ');
        char *src = last != NULL ? last + 1 : clk;
        while (*src == ' ') src++;
        free(time_out);
        time_out = strdup(src);
        if (date_out[0] == '\0' && last != NULL) {
            *last = '\0';
            char *d = clk;
            while (*d == ' ') d++;
            size_t dl = strlen(d);
            while (dl > 0 && d[dl - 1] == ' ') d[--dl] = '\0';
            free(date_out);
            date_out = strdup(d);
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
    if (b->bar_bg != NULL) gtk_widget_queue_draw(b->bar_bg);
}

void bsh_set_battery(void *handle, int visible, const unsigned char *icon, size_t icon_len, const unsigned char *text, size_t text_len) {
    (void)icon; (void)icon_len;
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    gboolean was = gtk_widget_get_visible(b->battery_box);
    gtk_widget_set_visible(b->battery_box, visible ? TRUE : FALSE);
    set_label_bytes(b->battery_label, text, text_len);
    b->battery_level = -1;
    if (text != NULL) {
        char tbuf[32];
        size_t tn = text_len < sizeof tbuf - 1 ? text_len : sizeof tbuf - 1;
        memcpy(tbuf, text, tn);
        tbuf[tn] = '\0';
        if (strchr(tbuf, '%') != NULL) {
            int lv = atoi(tbuf);
            if (lv >= 0 && lv <= 100) b->battery_level = lv;
        }
    }
    if (b->battery_gauge != NULL) gtk_widget_queue_draw(b->battery_gauge);
    pill_resize(b);
    if (visible && !was) pill_reveal(b, 1800, 0);
}

void bsh_set_panels(void *handle, int deck_open, int deck_tab, int sess, int overview) {
    (void)deck_open;
    (void)deck_tab;
    (void)sess;
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    if (overview != b->overview_open) {
        b->overview_open = overview ? 1 : 0;
        apply_workspace_state(b);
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
    if (b == NULL || b->weather_icon_label == NULL) return;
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
    if (b->bar_weather_icon != NULL) set_label_bytes(b->bar_weather_icon, icon, icon_len);
    if (b->bar_weather_temp != NULL) set_label_bytes(b->bar_weather_temp, temp, temp_len);
    if (b->bar_weather_desc != NULL) set_label_bytes(b->bar_weather_desc, desc, desc_len);
    if (b->bar_weather_btn != NULL) {
        char *dtip = dup_slice(desc, desc_len);
        char tip[192];
        snprintf(tip, sizeof tip, "%s · High %s / Low %s — click to refresh",
            dtip != NULL && dtip[0] != '\0' ? dtip : "Weather",
            hs != NULL ? hs : "—", ls != NULL ? ls : "—");
        gtk_widget_set_tooltip_text(b->bar_weather_btn, tip);
        free(dtip);
    }
    if (b->bar_weather_btn != NULL && !b->weather_bar_ready) {
        b->weather_bar_ready = 1;
        gtk_widget_set_visible(b->bar_weather_btn, TRUE);
    }
    int rise_m = bsh_parse_hhmm(sunrise, sunrise_len);
    int set_m = bsh_parse_hhmm(sunset, sunset_len);
    if (rise_m >= 0 && set_m > rise_m) {
        b->sunrise_min = rise_m;
        b->sunset_min = set_m;
        b->atmo_have_sun = 1;
    }
    char *ds = dup_slice(desc, desc_len);
    int pat = 0;
    if (ds != NULL) {
        for (char *q = ds; *q != '\0'; q++) {
            if (*q >= 'A' && *q <= 'Z') *q = (char)(*q - 'A' + 'a');
        }
        if (strstr(ds, "thunder") != NULL) pat = 10;
        else if (strstr(ds, "heavy snow") != NULL) pat = 9;
        else if (strstr(ds, "snow") != NULL || strstr(ds, "sleet") != NULL || strstr(ds, "hail") != NULL) pat = 8;
        else if (strstr(ds, "heavy rain") != NULL || strstr(ds, "heavy shower") != NULL) pat = 7;
        else if (strstr(ds, "drizzle") != NULL) pat = 5;
        else if (strstr(ds, "rain") != NULL || strstr(ds, "shower") != NULL) pat = 6;
        else if (strstr(ds, "fog") != NULL || strstr(ds, "mist") != NULL || strstr(ds, "haze") != NULL) pat = 4;
        else if (strstr(ds, "overcast") != NULL) pat = 3;
        else if (strstr(ds, "cloud") != NULL) pat = 2;
        else if (strstr(ds, "clear") != NULL || strstr(ds, "sun") != NULL) pat = 1;
        free(ds);
    }
    b->wx_pattern = pat;
    bsh_apply_atmosphere(b, 1);
    {
        const char *home = getenv("HOME");
        if (home != NULL) {
            char wpath[512];
            snprintf(wpath, sizeof wpath, "%s/.cache/bscene/weather", home);
            FILE *wf = fopen(wpath, "w");
            if (wf != NULL) {
                fprintf(wf, "weather=%d\n", pat);
                fclose(wf);
            }
        }
    }
}

void bsh_set_ambient(void *handle,
                     const unsigned char *clock, size_t clock_len,
                     const unsigned char *date, size_t date_len,
                     const unsigned char *next_meta, size_t next_meta_len,
                     const unsigned char *next_title, size_t next_title_len,
                     int next_state, int tasks,
                     const unsigned char *task_title, size_t task_title_len,
                     const unsigned char *context, size_t context_len,
                     const unsigned char *mood, size_t mood_len) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    (void)clock; (void)clock_len;
    (void)date; (void)date_len;
    (void)next_meta; (void)next_meta_len;
    (void)next_title; (void)next_title_len;
    (void)next_state; (void)tasks;
    (void)task_title; (void)task_title_len;
    if (context != NULL && context_len > 0u) {
        size_t n = context_len < sizeof(b->context) - 1u ? context_len : sizeof(b->context) - 1u;
        memcpy(b->context, context, n);
        b->context[n] = '\0';
    }
    if (mood != NULL && mood_len > 0u) {
        size_t n = mood_len < sizeof(b->mood) - 1u ? mood_len : sizeof(b->mood) - 1u;
        memcpy(b->mood, mood, n);
        b->mood[n] = '\0';
    }
    if (b->agenda_title_label != NULL) {
        char *t = dup_slice(next_title, next_title_len);
        const char *want = (t != NULL && t[0] != '\0') ? t : "Nothing scheduled";
        gtk_label_set_text(GTK_LABEL(b->agenda_title_label), want);
        set_class_flag(b->agenda_title_label, "agenda-now", next_state == 2);
        free(t);
    }
    if (b->agenda_meta_label != NULL) {
        char *m = dup_slice(next_meta, next_meta_len);
        gtk_label_set_text(GTK_LABEL(b->agenda_meta_label), m != NULL ? m : "");
        free(m);
    }
    bsh_update_focus_target(b);
}

void bsh_set_media_playing(void *handle, int playing) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL || b->media_chip == NULL) return;
    int on = playing ? 1 : 0;
    if (on == b->media_playing) return;
    b->media_playing = on;
    if (b->media_chip != NULL) gtk_widget_set_visible(b->media_chip, on ? TRUE : FALSE);
    pill_resize(b);
    if (on) pill_reveal(b, 1600, 0);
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
    pill_reveal(b, 1800, 0);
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
    b->volume_value = volume;
    b->volume_muted = muted ? 1 : 0;
    b->volume_mic_muted = mic_muted ? 1 : 0;
    update_volume_widgets(b);
    if (b->mic_icon != NULL) gtk_label_set_text(GTK_LABEL(b->mic_icon), mic_muted ? "󰍭" : "󰍬");
    if (b->mic_status != NULL) gtk_label_set_text(GTK_LABEL(b->mic_status), mic_muted ? "Muted" : "On");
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
    (void)text;
    (void)text_len;
    Bshell *b = (Bshell *)handle;
    if (b == NULL) return;
    int old_degraded = b->ts_ready && !b->ts_up;
    b->ts_ready = ready ? 1 : 0;
    b->ts_up = up ? 1 : 0;
    b->ts_state = state;
    int degraded = b->ts_ready && !b->ts_up;
    if (b->ts_indicator != NULL) {
        gtk_widget_set_visible(b->ts_indicator, degraded ? TRUE : FALSE);
        gtk_widget_queue_draw(b->ts_indicator);
        pill_resize(b);
    }
    if (degraded && !old_degraded) pill_reveal(b, 2000, 0);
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

static void bsh_reexec_process(void) {
    char exe[1024];
    ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (n <= 0) return;
    exe[n] = '\0';
    char cmd[4096];
    int fd = open("/proc/self/cmdline", O_RDONLY);
    if (fd < 0) return;
    ssize_t m = read(fd, cmd, sizeof cmd - 1);
    close(fd);
    if (m <= 0) return;
    cmd[m] = '\0';
    char *argv[64];
    int argc = 0;
    char *p = cmd;
    while (p < cmd + m && argc < 63) {
        size_t len = strlen(p);
        if (len == 0) break;
        argv[argc++] = p;
        p += len + 1;
    }
    argv[argc] = NULL;
    if (argc == 0) {
        argv[0] = exe;
        argv[1] = NULL;
    }
    const char *target = exe;
    if (argc > 0 && argv[0] != NULL && argv[0][0] == '/' && access(argv[0], X_OK) == 0) {
        target = argv[0];
    }
    execv(target, argv);
}

int bsh_pump(void *handle) {
    Bshell *b = (Bshell *)handle;
    if (b == NULL || b->closed) return 0;
    if (b->reload_requested) {
        b->reload_requested = 0;
        bsh_reexec_process();
    }
    int act = g_atomic_int_get(&b->hypr_active_new);
    if (act > 0 && g_atomic_int_compare_and_exchange(&b->hypr_active_new, act, 0)) {
        b->ws_optimistic_until = 0;
        if (act != b->ws_active) {
            b->ws_active = act;
            apply_workspace_state(b);
            pill_reveal(b, 1400, 0);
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
    if (b->sess_timer != 0) { g_source_remove(b->sess_timer); b->sess_timer = 0; }
    if (b->audio_feedback_timer != 0) { g_source_remove(b->audio_feedback_timer); b->audio_feedback_timer = 0; }
    if (b->pill_timer != 0) { g_source_remove(b->pill_timer); b->pill_timer = 0; }
    if (b->ui_timer != 0) { g_source_remove(b->ui_timer); b->ui_timer = 0; }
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
    if (b->stone_surface != NULL) cairo_surface_destroy(b->stone_surface);
    if (b->emblem_surface != NULL) cairo_surface_destroy(b->emblem_surface);
    if (b->bar_surface != NULL) cairo_surface_destroy(b->bar_surface);
    free(b->left); free(b->center); free(b->right); free(b->font); free(b->font_family);
    free(b->clock_date_text); free(b->clock_time_text); free(b->cal_date_source);
    g_free(b->hypr_socket);
    free(b);
}
