/* Headerless C23 shim: only the GLib/GIO/GTK ABI needed by gioextra. */
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef int gboolean;
typedef char gchar;
typedef void GSettings;
typedef void GObject;
typedef void GVariant;
typedef void GDBusConnection;
typedef void GdkDisplay;
typedef void GdkClipboard;
typedef void GFile;
typedef char **GStrv;
typedef void GtkWidget;
typedef void GtkPopover;
typedef void GtkGesture;
typedef void GListModel;
typedef void GdkEventSequence;
typedef void GtkEventController;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} GdkRectangle;


extern GSettings *g_settings_new(const char *schema_id);
extern void g_object_unref(void *object);
extern gboolean g_settings_get_boolean(GSettings *settings, const char *key);
extern gboolean g_settings_set_boolean(GSettings *settings, const char *key, gboolean value);
extern int32_t g_settings_get_int(GSettings *settings, const char *key);
extern gboolean g_settings_set_int(GSettings *settings, const char *key, int32_t value);
extern gchar *g_settings_get_string(GSettings *settings, const char *key);
extern gboolean g_settings_set_string(GSettings *settings, const char *key, const char *value);
extern GStrv g_settings_get_strv(GSettings *settings, const char *key);
extern void g_free(void *mem);
extern void g_strfreev(char **str_array);
extern GDBusConnection *g_bus_get_sync(int bus_type, void *cancellable, void *error);
extern GVariant *g_dbus_connection_call_sync(GDBusConnection *connection, const char *bus_name,
    const char *object_path, const char *interface_name, const char *method_name,
    GVariant *parameters, const void *reply_type, int flags, int timeout_msec,
    void *cancellable, void *error);
extern GVariant *g_variant_new(const char *format_string, ...);
extern void g_variant_get(GVariant *value, const char *format_string, ...);
extern void g_variant_unref(GVariant *value);
extern GdkDisplay *gdk_display_get_default(void);
extern GdkClipboard *gdk_display_get_clipboard(GdkDisplay *display);
extern void gdk_clipboard_set_text(GdkClipboard *clipboard, const char *text);
extern gboolean g_app_info_launch_default_for_uri(const char *uri, void *context, void *error);
extern GFile *g_file_new_for_path(const char *path);
extern gboolean g_file_trash(GFile *file, void *cancellable, void *error);

extern GListModel *gtk_window_get_toplevels(void);
extern void *g_list_model_get_item(GListModel *model, unsigned int position);
extern GtkGesture *gtk_gesture_click_new(void);
extern void gtk_gesture_single_set_button(GtkGesture *gesture, unsigned int button);
extern gboolean gtk_gesture_set_state(GtkGesture *gesture, int state);
extern gboolean gtk_gesture_get_point(GtkGesture *gesture, GdkEventSequence *sequence, double *x, double *y);
extern void gtk_widget_add_controller(GtkWidget *widget, GtkEventController *controller);
extern void gtk_event_controller_set_propagation_phase(GtkEventController *controller, int phase);
extern GtkWidget *gtk_widget_pick(GtkWidget *widget, double x, double y, int flags);
extern GtkWidget *gtk_widget_get_parent(GtkWidget *widget);
extern GtkWidget *gtk_widget_get_first_child(GtkWidget *widget);
extern GtkWidget *gtk_widget_get_next_sibling(GtkWidget *widget);
extern void gtk_menu_button_popup(void *menu_button);
extern unsigned int g_timeout_add(unsigned int interval, int (*function)(void *), void *data);
extern GtkEventController *gtk_event_controller_motion_new(void);
extern gboolean gtk_widget_has_css_class(GtkWidget *widget, const char *name);
extern void gtk_widget_add_css_class(GtkWidget *widget, const char *name);
extern char *gtk_widget_get_tooltip_text(GtkWidget *widget);
extern int gtk_widget_get_width(GtkWidget *widget);
extern int gtk_widget_get_height(GtkWidget *widget);
extern void gtk_widget_set_hexpand(GtkWidget *widget, gboolean expand);
extern void gtk_widget_set_halign(GtkWidget *widget, int align);
extern void gtk_widget_set_margin_start(GtkWidget *widget, int margin);
extern void gtk_widget_set_margin_end(GtkWidget *widget, int margin);
extern void gtk_widget_set_margin_top(GtkWidget *widget, int margin);
extern void gtk_widget_set_margin_bottom(GtkWidget *widget, int margin);
extern void gtk_widget_unparent(GtkWidget *widget);
extern GtkPopover *gtk_popover_new(void);
extern void gtk_widget_set_parent(GtkWidget *widget, GtkWidget *parent);
extern void gtk_popover_set_child(GtkPopover *popover, GtkWidget *child);
extern void gtk_popover_set_pointing_to(GtkPopover *popover, const GdkRectangle *rect);
extern void gtk_popover_set_has_arrow(GtkPopover *popover, gboolean has_arrow);
extern void gtk_popover_popup(GtkPopover *popover);
extern void gtk_popover_popdown(GtkPopover *popover);
extern GtkWidget *gtk_box_new(int orientation, int spacing);
extern void gtk_box_append(void *box, GtkWidget *child);
extern GtkWidget *gtk_button_new_with_label(const char *label);
extern unsigned long g_signal_connect_data(void *instance, const char *signal, void (*handler)(void),
    void *data, void (*destroy)(void *, void *), int flags);
extern uint32_t blood_gobj_idle_wake(uint32_t slot, int64_t payload);

uint64_t blood_gioextra_settings_new(const char *schema_id) {
    return (uint64_t)(uintptr_t)g_settings_new(schema_id);
}
void blood_gioextra_settings_unref(uint64_t raw) {
    if (raw) g_object_unref((void *)(uintptr_t)raw);
}
int32_t blood_gioextra_settings_get_boolean(uint64_t raw, const char *key) {
    if (!raw) return 0;
    return g_settings_get_boolean((GSettings *)(uintptr_t)raw, key) ? 1 : 0;
}
int32_t blood_gioextra_settings_set_boolean(uint64_t raw, const char *key, int32_t value) {
    if (!raw) return 0;
    return g_settings_set_boolean((GSettings *)(uintptr_t)raw, key, value != 0) ? 1 : 0;
}
int32_t blood_gioextra_settings_get_int(uint64_t raw, const char *key) {
    if (!raw) return 0;
    return g_settings_get_int((GSettings *)(uintptr_t)raw, key);
}
int32_t blood_gioextra_settings_set_int(uint64_t raw, const char *key, int32_t value) {
    if (!raw) return 0;
    return g_settings_set_int((GSettings *)(uintptr_t)raw, key, value) ? 1 : 0;
}
int64_t blood_gioextra_settings_get_string(uint64_t raw, const char *key, uint8_t *out, size_t cap) {
    if (!raw || !out) return -1;
    gchar *s = g_settings_get_string((GSettings *)(uintptr_t)raw, key);
    if (!s) return -1;
    size_t n = strlen(s);
    if (n > cap) { g_free(s); return -1; }
    memcpy(out, s, n);
    g_free(s);
    return (int64_t)n;
}
int32_t blood_gioextra_settings_set_string(uint64_t raw, const char *key, const char *value) {
    if (!raw || !value) return 0;
    return g_settings_set_string((GSettings *)(uintptr_t)raw, key, value) ? 1 : 0;
}
int64_t blood_gioextra_settings_get_strv(uint64_t raw, const char *key, uint8_t *out, size_t cap) {
    if (!raw || !out) return -1;
    char **v = g_settings_get_strv((GSettings *)(uintptr_t)raw, key);
    if (!v) return -1;
    size_t used = 0;
    for (size_t i = 0; v[i]; i++) {
        size_t n = strlen(v[i]);
        if (i > 0) {
            if (used + 1 > cap) { g_strfreev(v); return -1; }
            out[used++] = '\n';
        }
        if (used + n > cap) { g_strfreev(v); return -1; }
        memcpy(out + used, v[i], n);
        used += n;
    }
    g_strfreev(v);
    return (int64_t)used;
}
int32_t blood_gioextra_dbus_name_has_owner(const char *name) {
    GDBusConnection *c = g_bus_get_sync(2, NULL, NULL);
    if (!c) return 0;
    GVariant *res = g_dbus_connection_call_sync(c, "org.freedesktop.DBus", "/org/freedesktop/DBus",
        "org.freedesktop.DBus", "NameHasOwner", g_variant_new("(s)", name), NULL, 0, 1000, NULL, NULL);
    int32_t out = 0;
    if (res) {
        gboolean has = 0;
        g_variant_get(res, "(b)", &has);
        out = has ? 1 : 0;
        g_variant_unref(res);
    }
    g_object_unref(c);
    return out;
}
int32_t blood_gioextra_dbus_call_text(const char *bus_name, const char *obj_path, const char *iface,
                                      const char *method, const char *text, int32_t timeout_ms) {
    GDBusConnection *c = g_bus_get_sync(2, NULL, NULL);
    if (!c) return 0;
    GVariant *res = g_dbus_connection_call_sync(c, bus_name, obj_path, iface, method,
        g_variant_new("(s)", text), NULL, 0, timeout_ms, NULL, NULL);
    int32_t ok = res ? 1 : 0;
    if (res) g_variant_unref(res);
    g_object_unref(c);
    return ok;
}
int32_t blood_gioextra_clipboard_set_text(const char *text) {
    GdkDisplay *d = gdk_display_get_default();
    if (!d || !text) return 0;
    GdkClipboard *cb = gdk_display_get_clipboard(d);
    if (!cb) return 0;
    gdk_clipboard_set_text(cb, text);
    return 1;
}
int64_t blood_gioextra_clipboard_get_text(uint8_t *out, size_t cap) {
    (void)out;
    (void)cap;
    return -1;
}
int32_t blood_gioextra_open_uri(const char *uri) {
    return g_app_info_launch_default_for_uri(uri, NULL, NULL) ? 1 : 0;
}
int32_t blood_gioextra_trash_file(const char *path) {
    GFile *f = g_file_new_for_path(path);
    gboolean ok = g_file_trash(f, NULL, NULL);
    g_object_unref(f);
    return ok ? 1 : 0;
}
void blood_gioextra_free_string(uint64_t raw) { if (raw) g_free((void *)(uintptr_t)raw); }
void blood_gioextra_free_strv(uint64_t raw) { if (raw) g_strfreev((char **)(uintptr_t)raw); }

// ---- Row context menu (right-click popover) and window-size capture ----
// The declarative host owns its widgets, so the helpers find the toplevel window
// through GTK and attach a secondary-click gesture to it. The clicked row is
// recognized by the `arbor-row` CSS class and its full path tooltip.

#define ARBOR_PATH_CAP 4096u
#define ARBOR_ACTION_CAP 4200u

static char g_row_path[ARBOR_PATH_CAP];
static char g_pending_action[ARBOR_ACTION_CAP];
static int g_pending_ready = 0;
static uint32_t g_wake_tag = 0;
static int g_menu_installed = 0;
static GtkPopover *g_menu_popover = NULL;
static GtkWidget *g_main_window = NULL;
static GtkWidget *g_chart_widget = NULL;
static uint32_t g_chart_wake_tag = 0;
static int g_chart_timer_started = 0;
static double g_click_x = 0.0;
static double g_click_y = 0.0;
static int32_t g_click_w = 0;
static int32_t g_click_h = 0;
static int32_t g_click_n = 0;
static int g_click_ready = 0;
static double g_hover_x = 0.0;
static double g_hover_y = 0.0;
static int32_t g_hover_w = 0;
static int32_t g_hover_h = 0;
static int32_t g_hover_active = 0;
static int g_hover_ready = 0;
static int32_t g_last_width = 0;
static int32_t g_last_height = 0;

static void record_window_size(GtkWidget *win) {
    if (!win) return;
    int w = gtk_widget_get_width(win);
    int h = gtk_widget_get_height(win);
    if (w > 0 && h > 0) {
        g_last_width = w;
        g_last_height = h;
    }
}

static int on_window_close_request(GtkWidget *win, void *user_data) {
    (void)user_data;
    record_window_size(win);
    // Detach the context menu before the host tears the widget tree down.
    if (g_menu_popover) {
        gtk_popover_popdown(g_menu_popover);
        gtk_widget_unparent((GtkWidget *)g_menu_popover);
        g_menu_popover = NULL;
    }
    return 0; // allow the close
}

static void on_window_destroy(GtkWidget *win, void *user_data) {
    (void)user_data;
    record_window_size(win);
}

static void set_pending(const char *action) {
    int n = 0;
    while (action[n] != '\0') n++;
    size_t used = 0;
    for (int i = 0; i < n && used + 1 < ARBOR_ACTION_CAP; i++) g_pending_action[used++] = action[i];
    if (used + 1 < ARBOR_ACTION_CAP) g_pending_action[used++] = '\n';
    for (size_t i = 0; used + 1 < ARBOR_ACTION_CAP && g_row_path[i] != '\0'; i++) {
        g_pending_action[used++] = g_row_path[i];
    }
    g_pending_action[used] = '\0';
    g_pending_ready = 1;
}

static void on_menu_item(GtkWidget *button, void *user_data) {
    (void)button;
    const char *action = (const char *)user_data;
    set_pending(action);
    if (g_menu_popover) gtk_popover_popdown(g_menu_popover);
    if (g_wake_tag != 0) (void)blood_gobj_idle_wake(g_wake_tag, 0);
}

static void add_menu_item(GtkWidget *box, const char *label, const char *action) {
    GtkWidget *button = gtk_button_new_with_label(label);
    if (!button) return;
    gtk_widget_add_css_class(button, "flat");
    gtk_widget_set_halign(button, 1); // GTK_ALIGN_START
    gtk_widget_set_hexpand(button, 1);
    gtk_widget_set_margin_start(button, 6);
    gtk_widget_set_margin_end(button, 6);
    gtk_widget_set_margin_top(button, 2);
    gtk_widget_set_margin_bottom(button, 2);
    g_signal_connect_data(button, "clicked", (void (*)(void))on_menu_item, (void *)action, NULL, 0);
    gtk_box_append(box, button);
}

// One popover lives for the whole session: it is built once, parented to the
// window's first child, and only re-positioned and popped up on each click.
static void show_row_menu(GtkWidget *window, double x, double y) {
    if (!g_menu_popover) {
        GtkPopover *popover = gtk_popover_new();
        if (!popover) return;
        GtkWidget *box = gtk_box_new(1, 0); // GTK_ORIENTATION_VERTICAL
        if (!box) {
            g_object_unref(popover);
            return;
        }
        gtk_widget_set_margin_start(box, 4);
        gtk_widget_set_margin_end(box, 4);
        gtk_widget_set_margin_top(box, 4);
        gtk_widget_set_margin_bottom(box, 4);
        add_menu_item(box, "Open Externally", "open");
        add_menu_item(box, "Copy Path to Clipboard", "copy");
        add_menu_item(box, "Move to Trash", "trash");
        gtk_popover_set_child(popover, box);
        gtk_popover_set_has_arrow(popover, 0);
        GtkWidget *anchor = gtk_widget_get_first_child(window);
        if (!anchor) anchor = window;
        gtk_widget_set_parent((GtkWidget *)popover, anchor);
        g_menu_popover = popover;
    }
    GdkRectangle rect;
    rect.x = (int)x;
    rect.y = (int)y;
    rect.width = 1;
    rect.height = 1;
    gtk_popover_set_pointing_to(g_menu_popover, &rect);
    gtk_popover_popup(g_menu_popover);
}

static void on_secondary_press(GtkGesture *gesture, int n_press, double x, double y, void *user_data) {
    (void)n_press;
    GtkWidget *window = (GtkWidget *)user_data;
    if (!window) return;
    GtkWidget *hit = gtk_widget_pick(window, x, y, 0);
    GtkWidget *row = NULL;
    while (hit) {
        if (gtk_widget_has_css_class(hit, "arbor-row")) {
            row = hit;
            break;
        }
        hit = gtk_widget_get_parent(hit);
    }
    if (!row) return;
    char *tip = gtk_widget_get_tooltip_text(row);
    if (!tip || tip[0] == '\0') {
        if (tip) g_free(tip);
        return;
    }
    size_t used = 0;
    for (size_t i = 0; used + 1 < ARBOR_PATH_CAP && tip[i] != '\0'; i++) g_row_path[used++] = tip[i];
    g_row_path[used] = '\0';
    g_free(tip);
    (void)gtk_gesture_set_state(gesture, 1); // GTK_EVENT_SEQUENCE_CLAIMED
    show_row_menu(window, x, y);
}

int32_t blood_gioextra_install_row_menu(uint32_t wake_tag) {
    g_wake_tag = wake_tag;
    if (g_menu_installed) return 1;
    GListModel *model = gtk_window_get_toplevels();
    if (!model) return 0;
    GtkWidget *window = (GtkWidget *)g_list_model_get_item(model, 0);
    if (!window) return 0;
    g_main_window = window;
    GtkGesture *gesture = gtk_gesture_click_new();
    if (gesture) {
        gtk_gesture_single_set_button(gesture, 3);
        gtk_event_controller_set_propagation_phase((GtkEventController *)gesture, 1); // CAPTURE
        g_signal_connect_data(gesture, "pressed", (void (*)(void))on_secondary_press, window, NULL, 0);
        gtk_widget_add_controller(window, (GtkEventController *)gesture);
    }
    g_signal_connect_data(window, "close-request", (void (*)(void))on_window_close_request, NULL, NULL, 0);
    g_signal_connect_data(window, "destroy", (void (*)(void))on_window_destroy, NULL, NULL, 0);
    g_menu_installed = 1;
    return 1;
}

static GtkWidget *find_widget_css(GtkWidget *root, const char *css_class) {
    if (!root) return NULL;
    if (gtk_widget_has_css_class(root, css_class)) return root;
    GtkWidget *child = gtk_widget_get_first_child(root);
    while (child) {
        GtkWidget *hit = find_widget_css(child, css_class);
        if (hit) return hit;
        child = gtk_widget_get_next_sibling(child);
    }
    return NULL;
}

static void on_chart_pressed(void *gesture, int n_press, double x, double y, void *user_data) {
    (void)gesture;
    GtkWidget *chart = (GtkWidget *)user_data;
    if (!chart) return;
    g_click_x = x;
    g_click_y = y;
    g_click_w = (int32_t)gtk_widget_get_width(chart);
    g_click_h = (int32_t)gtk_widget_get_height(chart);
    g_click_n = (int32_t)n_press;
    g_click_ready = 1;
    if (g_chart_wake_tag != 0) (void)blood_gobj_idle_wake(g_chart_wake_tag, 0);
}

static void on_chart_motion(void *controller, double x, double y, void *user_data) {
    (void)controller;
    GtkWidget *chart = (GtkWidget *)user_data;
    if (!chart) return;
    g_hover_x = x;
    g_hover_y = y;
    g_hover_w = (int32_t)gtk_widget_get_width(chart);
    g_hover_h = (int32_t)gtk_widget_get_height(chart);
    g_hover_active = 1;
    g_hover_ready = 1;
    if (g_chart_wake_tag != 0) (void)blood_gobj_idle_wake(g_chart_wake_tag, 0);
}

static void on_chart_leave(void *controller, void *user_data) {
    (void)controller;
    (void)user_data;
    g_hover_active = 0;
    g_hover_ready = 1;
    if (g_chart_wake_tag != 0) (void)blood_gobj_idle_wake(g_chart_wake_tag, 0);
}

static int ensure_chart_gesture_cb(void *data) {
    (void)data;
    if (!g_main_window) return 1;
    GtkWidget *chart = find_widget_css(g_main_window, "arbor-chart");
    if (!chart) {
        g_chart_widget = NULL;
        return 1;
    }
    if (chart == g_chart_widget) return 1;
    g_chart_widget = chart;
    GtkGesture *gesture = gtk_gesture_click_new();
    if (gesture) {
        gtk_gesture_single_set_button(gesture, 1);
        gtk_event_controller_set_propagation_phase((GtkEventController *)gesture, 1); // CAPTURE
        g_signal_connect_data(gesture, "pressed", (void (*)(void))on_chart_pressed, chart, NULL, 0);
        gtk_widget_add_controller(chart, (GtkEventController *)gesture);
    }
    GtkEventController *motion = gtk_event_controller_motion_new();
    if (motion) {
        gtk_event_controller_set_propagation_phase(motion, 1); // CAPTURE
        g_signal_connect_data(motion, "motion", (void (*)(void))on_chart_motion, chart, NULL, 0);
        g_signal_connect_data(motion, "leave", (void (*)(void))on_chart_leave, chart, NULL, 0);
        gtk_widget_add_controller(chart, motion);
    }
    return 1;
}

int32_t blood_gioextra_install_chart_gestures(uint32_t wake_tag) {
    g_chart_wake_tag = wake_tag;
    if (!g_chart_timer_started) {
        g_chart_timer_started = 1;
        (void)g_timeout_add(250u, ensure_chart_gesture_cb, NULL);
    }
    (void)ensure_chart_gesture_cb(NULL);
    return 1;
}

int32_t blood_gioextra_take_chart_click(double *x, double *y, int32_t *w, int32_t *h, int32_t *n) {
    if (!g_click_ready || !x || !y || !w || !h || !n) return 0;
    *x = g_click_x;
    *y = g_click_y;
    *w = g_click_w;
    *h = g_click_h;
    *n = g_click_n;
    g_click_ready = 0;
    return 1;
}

int32_t blood_gioextra_take_chart_hover(double *x, double *y, int32_t *w, int32_t *h, int32_t *active) {
    if (!g_hover_ready || !x || !y || !w || !h || !active) return 0;
    *x = g_hover_x;
    *y = g_hover_y;
    *w = g_hover_w;
    *h = g_hover_h;
    *active = g_hover_active;
    g_hover_ready = 0;
    return 1;
}

int32_t blood_gioextra_popup_main_menu(void) {
    if (!g_main_window) return 0;
    GtkWidget *btn = find_widget_css(g_main_window, "main-menu");
    if (!btn) return 0;
    gtk_menu_button_popup((void *)btn);
    return 1;
}

int32_t blood_gioextra_show_row_menu_for_path(const char *path) {
    if (!g_main_window || !path || path[0] == '\0') return 0;
    size_t used = 0;
    for (size_t i = 0; used + 1 < ARBOR_PATH_CAP && path[i] != '\0'; i++) g_row_path[used++] = path[i];
    g_row_path[used] = '\0';
    show_row_menu(g_main_window, 24.0, 72.0);
    return 1;
}

int64_t blood_gioextra_take_row_action(uint8_t *out, size_t cap) {
    if (!g_pending_ready || !out || cap == 0) return -1;
    size_t n = strlen(g_pending_action);
    if (n > cap) {
        g_pending_ready = 0;
        g_pending_action[0] = '\0';
        return -1;
    }
    memcpy(out, g_pending_action, n);
    g_pending_ready = 0;
    g_pending_action[0] = '\0';
    return (int64_t)n;
}

int32_t blood_gioextra_window_last_width(void) { return g_last_width; }
int32_t blood_gioextra_window_last_height(void) { return g_last_height; }
