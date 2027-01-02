#define _POSIX_C_SOURCE 200809L
#include <gio/gio.h>
#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *app;
    char *summary;
    int urgency;
} PendingEvent;

typedef struct {
    GDBusConnection *conn;
    guint reg_id;
    guint owner_id;
    GQueue queue;
    guint32 next_id;
    int acquired;
    int failed;
    char error[256];
} Perimeter;

static const gchar *NOTIFY_XML =
    "<node>"
    "  <interface name='org.freedesktop.Notifications'>"
    "    <method name='GetCapabilities'>"
    "      <arg type='as' direction='out'/>"
    "    </method>"
    "    <method name='Notify'>"
    "      <arg name='app_name' type='s' direction='in'/>"
    "      <arg name='replaces_id' type='u' direction='in'/>"
    "      <arg name='app_icon' type='s' direction='in'/>"
    "      <arg name='summary' type='s' direction='in'/>"
    "      <arg name='body' type='s' direction='in'/>"
    "      <arg name='actions' type='as' direction='in'/>"
    "      <arg name='hints' type='a{sv}' direction='in'/>"
    "      <arg name='expire_timeout' type='i' direction='in'/>"
    "      <arg name='id' type='u' direction='out'/>"
    "    </method>"
    "    <method name='CloseNotification'>"
    "      <arg name='id' type='u' direction='in'/>"
    "    </method>"
    "    <method name='GetServerInformation'>"
    "      <arg type='s' direction='out'/>"
    "      <arg type='s' direction='out'/>"
    "      <arg type='s' direction='out'/>"
    "      <arg type='s' direction='out'/>"
    "    </method>"
    "    <signal name='NotificationClosed'>"
    "      <arg name='id' type='u'/>"
    "      <arg name='reason' type='u'/>"
    "    </signal>"
    "    <signal name='ActionInvoked'>"
    "      <arg name='id' type='u'/>"
    "      <arg name='action_key' type='s'/>"
    "    </signal>"
    "  </interface>"
    "</node>";

static void pump(void) {
    while (g_main_context_iteration(NULL, FALSE)) {}
}

static char *sanitize_utf8(const char *in, size_t max) {
    GString *s = g_string_new("");
    if (in != NULL) {
        for (const unsigned char *p = (const unsigned char *)in; *p != '\0'; p++) {
            if (*p < 0x20u || *p == 0x7fu) {
                g_string_append_c(s, ' ');
            } else {
                g_string_append_c(s, (char)*p);
            }
        }
    }
    g_strstrip(s->str);
    if (s->len > max) {
        g_string_truncate(s, max);
        while (s->len > 0 && !g_utf8_validate(s->str, (gssize)s->len, NULL)) {
            g_string_truncate(s, s->len - 1u);
        }
    }
    return g_string_free(s, FALSE);
}

static void on_method_call(GDBusConnection *conn, const gchar *sender, const gchar *object_path,
                           const gchar *interface_name, const gchar *method_name,
                           GVariant *parameters, GDBusMethodInvocation *inv, gpointer user_data) {
    (void)conn;
    (void)sender;
    (void)object_path;
    (void)interface_name;
    Perimeter *p = user_data;
    if (strcmp(method_name, "GetCapabilities") == 0) {
        const gchar *caps[] = { "body", "body-markup", NULL };
        g_dbus_method_invocation_return_value(inv, g_variant_new("(^as)", caps));
        return;
    }
    if (strcmp(method_name, "GetServerInformation") == 0) {
        g_dbus_method_invocation_return_value(inv,
            g_variant_new("(ssss)", "bperimeter", "blood-apps", "0.1.0", "1.2"));
        return;
    }
    if (strcmp(method_name, "CloseNotification") == 0) {
        g_dbus_method_invocation_return_value(inv, g_variant_new("()"));
        return;
    }
    if (strcmp(method_name, "Notify") == 0) {
        const gchar *app_name = "";
        guint32 replaces_id = 0;
        const gchar *icon = "";
        const gchar *summary = "";
        const gchar *body = "";
        gchar **actions = NULL;
        GVariant *hints = NULL;
        gint32 expire = 0;
        g_variant_get(parameters, "(&su&s&s&s^as@a{sv}i)",
                      &app_name, &replaces_id, &icon, &summary, &body,
                      &actions, &hints, &expire);
        (void)replaces_id;
        (void)icon;
        (void)body;
        (void)expire;
        guchar urgency = 1;
        if (hints != NULL) {
            guchar u = 1;
            if (g_variant_lookup(hints, "urgency", "y", &u)) {
                urgency = u > 2u ? 2u : u;
            }
        }
        PendingEvent *ev = g_new0(PendingEvent, 1);
        ev->app = sanitize_utf8(app_name, 48u);
        ev->summary = sanitize_utf8(summary, 110u);
        ev->urgency = (int)urgency;
        char *tmp = sanitize_utf8(ev->app, 48u);
        g_free(ev->app);
        ev->app = tmp;
        g_queue_push_tail(&p->queue, ev);
        p->next_id += 1u;
        g_variant_unref(hints);
        g_strfreev(actions);
        g_dbus_method_invocation_return_value(inv, g_variant_new("(u)", p->next_id));
        return;
    }
    g_dbus_method_invocation_return_dbus_error(inv, "org.freedesktop.Notifications.Error.UnknownMethod",
                                               "unknown method");
}

static const GDBusInterfaceVTable VTABLE = {
    on_method_call,
    NULL,
    NULL,
    { 0 }
};

static void on_name_acquired(GDBusConnection *conn, const gchar *name, gpointer user_data) {
    (void)conn;
    (void)name;
    Perimeter *p = user_data;
    p->acquired = 1;
}

static void on_name_lost(GDBusConnection *conn, const gchar *name, gpointer user_data) {
    (void)conn;
    (void)name;
    Perimeter *p = user_data;
    if (!p->acquired) p->failed = 1;
}

void *bp_start(int replace, char *err, size_t err_cap) {
    if (err != NULL && err_cap > 0) err[0] = '\0';
    Perimeter *p = calloc(1, sizeof *p);
    if (p == NULL) return NULL;
    g_queue_init(&p->queue);
    GError *e = NULL;
    p->conn = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, &e);
    if (p->conn == NULL) {
        if (err != NULL && err_cap > 0) snprintf(err, (size_t)err_cap, "session bus: %s", e ? e->message : "unavailable");
        if (e != NULL) g_error_free(e);
        free(p);
        return NULL;
    }
    GDBusNodeInfo *info = g_dbus_node_info_new_for_xml(NOTIFY_XML, &e);
    if (info == NULL) {
        if (err != NULL && err_cap > 0) snprintf(err, (size_t)err_cap, "introspection: %s", e ? e->message : "bad xml");
        if (e != NULL) g_error_free(e);
        g_object_unref(p->conn);
        free(p);
        return NULL;
    }
    p->reg_id = g_dbus_connection_register_object(p->conn, "/org/freedesktop/Notifications",
        info->interfaces[0], &VTABLE, p, NULL, &e);
    g_dbus_node_info_unref(info);
    if (p->reg_id == 0u) {
        if (err != NULL && err_cap > 0) snprintf(err, (size_t)err_cap, "register object: %s", e ? e->message : "failed");
        if (e != NULL) g_error_free(e);
        g_object_unref(p->conn);
        free(p);
        return NULL;
    }
    GBusNameOwnerFlags flags = replace ? G_BUS_NAME_OWNER_FLAGS_REPLACE : G_BUS_NAME_OWNER_FLAGS_NONE;
    p->owner_id = g_bus_own_name_on_connection(p->conn, "org.freedesktop.Notifications", flags,
                                               on_name_acquired, on_name_lost, p, NULL);
    for (int i = 0; i < 400 && !p->acquired && !p->failed; i++) {
        pump();
        g_usleep(5000);
    }
    if (!p->acquired) {
        if (err != NULL && err_cap > 0) snprintf(err, (size_t)err_cap,
            "could not own org.freedesktop.Notifications (another notification daemon is running)");
        g_bus_unown_name(p->owner_id);
        g_dbus_connection_unregister_object(p->conn, p->reg_id);
        g_object_unref(p->conn);
        free(p);
        return NULL;
    }
    return p;
}

int bp_poll(void *handle, char *out, size_t cap) {
    Perimeter *p = handle;
    if (p == NULL) return -1;
    pump();
    PendingEvent *ev = g_queue_pop_head(&p->queue);
    if (ev == NULL) return 0;
    int n = snprintf(out, cap, "%s\t%s\t%d", ev->app ? ev->app : "", ev->summary ? ev->summary : "", ev->urgency);
    if (n < 0) n = 0;
    if ((size_t)n >= cap) n = (int)(cap - 1u);    g_free(ev->app);
    g_free(ev->summary);
    g_free(ev);
    return n;
}

void bp_stop(void *handle) {
    Perimeter *p = handle;
    if (p == NULL) return;
    while (!g_queue_is_empty(&p->queue)) {
        PendingEvent *ev = g_queue_pop_head(&p->queue);
        g_free(ev->app);
        g_free(ev->summary);
        g_free(ev);
    }
    if (p->owner_id != 0u) g_bus_unown_name(p->owner_id);
    if (p->reg_id != 0u && p->conn != NULL) g_dbus_connection_unregister_object(p->conn, p->reg_id);
    if (p->conn != NULL) g_object_unref(p->conn);
    free(p);
}

typedef struct {
    int r;
    int g;
    int b;
} CssColor;

static CssColor parse_color(const char *hex) {
    CssColor c = { 21, 41, 49 };
    if (hex != NULL && strlen(hex) >= 7u && hex[0] == '#') {
        unsigned int r = 0, g = 0, b = 0;
        if (sscanf(hex + 1, "%2x%2x%2x", &r, &g, &b) == 3) {
            c.r = (int)r; c.g = (int)g; c.b = (int)b;
        }
    }
    return c;
}

static int overlay_closed = 0;
static GMainLoop *overlay_loop = NULL;

static void on_css_error(GtkCssProvider *provider, GtkCssSection *section, GError *error, gpointer data) {
    (void)provider;
    (void)section;
    (void)data;
    fprintf(stderr, "bperimeter: css error: %s\n", error->message);
}

static void overlay_quit(void) {
    overlay_closed = 1;
    if (overlay_loop != NULL) g_main_loop_quit(overlay_loop);
}

static void overlay_close_cb(GtkWidget *w, gpointer data) {
    (void)w;
    (void)data;
    overlay_quit();
}

static gboolean overlay_timeout_cb(gpointer data) {
    (void)data;
    overlay_quit();
    return G_SOURCE_CONTINUE;
}

static gboolean overlay_key_cb(GtkEventControllerKey *ctrl, guint keyval, guint keycode, GdkModifierType state, gpointer data) {
    (void)ctrl;
    (void)keycode;
    (void)state;
    (void)data;
    if (keyval == GDK_KEY_Escape || keyval == GDK_KEY_Return || keyval == GDK_KEY_KP_Enter || keyval == GDK_KEY_space) {
        overlay_quit();
        return TRUE;
    }
    return FALSE;
}

static GtkWidget *css_label(const char *text, const char *cls) {
    GtkWidget *l = gtk_label_new(text);
    gtk_widget_set_halign(l, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(l), 0.0f);
    if (cls != NULL) gtk_widget_add_css_class(l, cls);
    return l;
}

int bp_overlay_show(const char *title, const char *subtitle, const char *rows, const char *footer,
                    const char *accent_hex, const char *bg_hex, const char *fg_hex, const char *muted_hex,
                    int timeout_ms) {
    if (!gtk_init_check()) {
        fprintf(stderr, "bperimeter: cannot initialise GTK\n");
        return 1;
    }
    overlay_closed = 0;
    CssColor accent = parse_color(accent_hex);
    CssColor bg = parse_color(bg_hex);
    CssColor fg = parse_color(fg_hex);
    CssColor muted = parse_color(muted_hex);

    GString *css = g_string_new("");
    g_string_append(css, "window { background-color: transparent; }\n");
    g_string_append(css, ".bp-root { background-color: transparent; }\n");
    g_string_append(css, ".bp-bg { background-color: transparent; }\n");
    g_string_append_printf(css,
        ".bp-card { background-color: rgba(%d,%d,%d,0.95); border: 1px solid rgba(%d,%d,%d,0.40); border-radius: 8px; padding: 22px 26px 18px 26px; }\n",
        bg.r, bg.g, bg.b, accent.r, accent.g, accent.b);
    g_string_append_printf(css, ".bp-kicker { font-family: \"OpenMono\"; font-size: 11px; font-weight: 700; color: rgb(%d,%d,%d); }\n", accent.r, accent.g, accent.b);
    g_string_append_printf(css, ".bp-title { font-family: \"OpenMono\"; font-size: 27px; font-weight: 600; color: rgb(%d,%d,%d); margin-top: 4px; }\n", fg.r, fg.g, fg.b);
    g_string_append_printf(css, ".bp-sub { font-family: \"OpenMono\"; font-size: 11px; color: rgb(%d,%d,%d); margin-top: 2px; }\n", muted.r, muted.g, muted.b);
    g_string_append_printf(css, ".bp-rule { background-color: rgba(%d,%d,%d,0.30); min-height: 1px; margin-top: 16px; margin-bottom: 8px; }\n", accent.r, accent.g, accent.b);
    g_string_append(css, ".bp-row { padding-top: 7px; padding-bottom: 7px; }\n");
    g_string_append_printf(css, ".bp-app { font-family: \"OpenMono\"; font-size: 14px; font-weight: 700; color: rgb(%d,%d,%d); }\n", fg.r, fg.g, fg.b);
    g_string_append_printf(css, ".bp-app-urgent { font-family: \"OpenMono\"; font-size: 14px; font-weight: 700; color: rgb(%d,%d,%d); }\n", accent.r, accent.g, accent.b);
    g_string_append_printf(css, ".bp-count { font-family: \"OpenMono\"; font-size: 11px; font-weight: 700; color: rgb(10,15,18); background-color: rgb(%d,%d,%d); border-radius: 4px; padding: 2px 8px; }\n", accent.r, accent.g, accent.b);
    g_string_append_printf(css, ".bp-rowtitle { font-family: \"OpenMono\"; font-size: 12px; color: rgb(%d,%d,%d); }\n", muted.r, muted.g, muted.b);
    g_string_append_printf(css, ".bp-empty { font-family: \"OpenMono\"; font-size: 14px; color: rgb(%d,%d,%d); padding-top: 18px; padding-bottom: 18px; }\n", muted.r, muted.g, muted.b);
    g_string_append_printf(css, ".bp-foot { font-family: \"OpenMono\"; font-size: 10px; color: rgb(%d,%d,%d); margin-top: 14px; }\n", muted.r, muted.g, muted.b);
    GtkCssProvider *provider = gtk_css_provider_new();
    g_signal_connect(provider, "parsing-error", G_CALLBACK(on_css_error), NULL);
    gtk_css_provider_load_from_string(provider, css->str);
    g_string_free(css, TRUE);
    GdkDisplay *display = gdk_display_get_default();
    if (display == NULL) {
        g_object_unref(provider);
        return 1;
    }
    gtk_style_context_add_provider_for_display(display, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    GtkWidget *win = gtk_window_new();
    gtk_window_set_decorated(GTK_WINDOW(win), FALSE);
    gtk_window_set_resizable(GTK_WINDOW(win), FALSE);
    gtk_widget_add_css_class(win, "bp-root");
    gtk_layer_init_for_window(GTK_WINDOW(win));
    gtk_layer_set_namespace(GTK_WINDOW(win), "bperimeter");
    gtk_layer_set_layer(GTK_WINDOW(win), GTK_LAYER_SHELL_LAYER_OVERLAY);
    gtk_layer_set_exclusive_zone(GTK_WINDOW(win), -1);
    gtk_layer_set_keyboard_mode(GTK_WINDOW(win), GTK_LAYER_SHELL_KEYBOARD_MODE_ON_DEMAND);

    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class(card, "bp-card");
    gtk_widget_set_size_request(card, 760, -1);
    gtk_window_set_child(GTK_WINDOW(win), card);

    GtkWidget *kicker = css_label("P E R I M E T E R", "bp-kicker");
    gtk_box_append(GTK_BOX(card), kicker);
    if (title != NULL && title[0] != '\0') gtk_box_append(GTK_BOX(card), css_label(title, "bp-title"));
    if (subtitle != NULL && subtitle[0] != '\0') gtk_box_append(GTK_BOX(card), css_label(subtitle, "bp-sub"));
    GtkWidget *rule = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_add_css_class(rule, "bp-rule");
    gtk_widget_set_hexpand(rule, TRUE);
    gtk_box_append(GTK_BOX(card), rule);

    int rows_added = 0;
    if (rows != NULL && rows[0] != '\0') {
        gchar **lines = g_strsplit(rows, "\n", -1);
        for (int i = 0; lines[i] != NULL; i++) {
            if (lines[i][0] == '\0') continue;
            gchar **cols = g_strsplit(lines[i], "\t", 4);
            const char *app = cols[0] != NULL ? cols[0] : "";
            const char *count = cols[1] != NULL ? cols[1] : "";
            const char *rowtitle = cols[2] != NULL ? cols[2] : "";
            const char *urgent = cols[3] != NULL ? cols[3] : "1";
            GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
            gtk_widget_add_css_class(row, "bp-row");
            GtkWidget *appl = css_label(app, strcmp(urgent, "2") == 0 ? "bp-app-urgent" : "bp-app");
            gtk_widget_set_size_request(appl, 180, -1);
            gtk_label_set_ellipsize(GTK_LABEL(appl), PANGO_ELLIPSIZE_END);
            gtk_box_append(GTK_BOX(row), appl);
            if (count[0] != '\0' && strcmp(count, "1") != 0) {
                GtkWidget *cnt = gtk_label_new(count);
                gtk_widget_add_css_class(cnt, "bp-count");
                gtk_widget_set_valign(cnt, GTK_ALIGN_CENTER);
                gtk_widget_set_size_request(cnt, 42, -1);
                gtk_box_append(GTK_BOX(row), cnt);
            } else {
                GtkWidget *spacer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
                gtk_widget_set_size_request(spacer, 42, -1);
                gtk_box_append(GTK_BOX(row), spacer);
            }
            GtkWidget *tl = css_label(rowtitle, "bp-rowtitle");
            gtk_widget_set_hexpand(tl, TRUE);
            gtk_label_set_ellipsize(GTK_LABEL(tl), PANGO_ELLIPSIZE_END);
            gtk_box_append(GTK_BOX(row), tl);
            gtk_box_append(GTK_BOX(card), row);
            rows_added += 1;
            g_strfreev(cols);
        }
        g_strfreev(lines);
    }
    if (rows_added == 0) {
        GtkWidget *empty = gtk_label_new("Nothing waiting. The edge is still.");
        gtk_widget_set_halign(empty, GTK_ALIGN_START);
        gtk_widget_add_css_class(empty, "bp-empty");
        gtk_box_append(GTK_BOX(card), empty);
    }
    if (footer != NULL && footer[0] != '\0') {
        gtk_box_append(GTK_BOX(card), css_label(footer, "bp-foot"));
    }

    GtkEventController *keys = gtk_event_controller_key_new();
    g_signal_connect(keys, "key-pressed", G_CALLBACK(overlay_key_cb), NULL);
    gtk_widget_add_controller(win, keys);
    GtkGesture *click = gtk_gesture_click_new();
    g_signal_connect(click, "released", G_CALLBACK(overlay_close_cb), NULL);
    gtk_widget_add_controller(win, GTK_EVENT_CONTROLLER(click));

    gtk_window_present(GTK_WINDOW(win));
    GMainLoop *loop = g_main_loop_new(NULL, FALSE);
    overlay_loop = loop;
    guint tid = g_timeout_add((guint)(timeout_ms > 0 ? timeout_ms : 8000), overlay_timeout_cb, NULL);
    g_main_loop_run(loop);
    if (tid != 0u) g_source_remove(tid);
    overlay_loop = NULL;
    gtk_window_destroy(GTK_WINDOW(win));
    pump();
    g_main_loop_unref(loop);
    g_object_unref(provider);
    return 0;
}
