/* Headerless C23 shim: only the GLib/GIO/GTK ABI needed by gioextra. */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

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
typedef unsigned long GType;
typedef void (*GDBusSignalCallback)(void *connection, const char *sender_name, const char *object_path,
    const char *interface_name, const char *signal_name, void *parameters, void *user_data);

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
extern void *g_file_monitor_directory(GFile *file, int flags, void *cancellable, void **error);
extern int g_file_monitor_cancel(void *monitor);
extern unsigned int g_source_remove(unsigned int tag);
extern void g_error_free(void *error);

/* GError ABI (GQuark domain is uint32, code int, message char*). */
typedef struct {
    uint32_t domain;
    int code;
    char *message;
} BloodGError;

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
extern const char *gtk_widget_get_tooltip_text(GtkWidget *widget);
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
extern unsigned long g_dbus_connection_signal_subscribe(void *connection, const char *sender,
    const char *interface_name, const char *member, const char *object_path, const char *arg0,
    int flags, GDBusSignalCallback callback, void *user_data, void (*destroy_data)(void *));
extern int g_dbus_connection_emit_signal(void *connection, const char *destination_bus_name,
    const char *object_path, const char *interface_name, const char *signal_name,
    void *parameters, void *error);
extern GType gtk_button_get_type(void);
extern GType adw_toast_overlay_get_type(void);
extern int g_type_check_instance_is_a(void *instance, GType iface_type);
extern void gtk_window_set_title(GtkWidget *window, const char *title);
extern void gtk_window_present(GtkWidget *window);
extern uint64_t adw_toast_new(const char *title);
extern void adw_toast_set_timeout(uint64_t toast, unsigned int timeout);
extern void adw_toast_set_button_label(uint64_t toast, const char *label);
extern void adw_toast_set_action_name(uint64_t toast, const char *action);
extern void adw_toast_set_priority(uint64_t toast, int priority);
extern void adw_toast_overlay_add_toast(uint64_t overlay, uint64_t toast);
extern void *g_simple_action_new(const char *name, const void *parameter_type);
extern void g_action_map_add_action(void *action_map, void *action);
extern void *adw_alert_dialog_new(const char *heading, const char *body);
extern void adw_alert_dialog_add_response(void *dialog, const char *id, const char *label);
extern void adw_alert_dialog_set_response_appearance(void *dialog, const char *id, int appearance);
extern void adw_alert_dialog_set_default_response(void *dialog, const char *id);
extern void adw_alert_dialog_set_close_response(void *dialog, const char *id);
extern void adw_dialog_present(void *dialog, void *parent);

// ---- Native About / Preferences / Shortcuts dialogs + folder chooser ----
extern void *gtk_window_new(void);
extern void gtk_widget_set_valign(void *widget, int align);
extern void gtk_window_set_child(void *window, void *child);
extern void gtk_window_set_modal(void *window, int modal);
extern void gtk_window_set_transient_for(void *window, void *parent);
extern void gtk_window_set_default_size(void *window, int width, int height);
extern void gtk_window_close(void *window);
extern void gtk_window_destroy(void *window);
extern void gtk_widget_set_vexpand(void *widget, int expand);
extern void gtk_widget_set_tooltip_text(void *widget, const char *text);
extern void *gtk_separator_new(int orientation);
extern void *gtk_check_button_new_with_label(const char *label);
extern int gtk_check_button_get_active(void *check);
extern void gtk_check_button_set_active(void *check, int active);
extern void *gtk_file_chooser_widget_new(int action);
extern void *gtk_file_chooser_get_file(void *chooser);
extern char *g_file_get_path(void *file);
extern int g_file_query_file_type(void *file, int flags, void *cancellable);
extern void *gtk_event_controller_key_new(void);
extern void *gtk_button_new_from_icon_name(const char *icon_name);
extern void adw_dialog_set_title(void *dialog, const char *title);
extern void *adw_about_dialog_new(void);
extern void adw_about_dialog_set_application_name(void *dialog, const char *name);
extern void adw_about_dialog_set_application_icon(void *dialog, const char *icon);
extern void adw_about_dialog_set_version(void *dialog, const char *version);
extern void adw_about_dialog_set_comments(void *dialog, const char *comments);
extern void adw_about_dialog_set_developer_name(void *dialog, const char *name);
extern void adw_about_dialog_set_website(void *dialog, const char *website);
extern void adw_about_dialog_set_issue_url(void *dialog, const char *issue_url);
extern void adw_about_dialog_add_link(void *dialog, const char *title, const char *url);
extern void adw_about_dialog_add_credit_section(void *dialog, const char *name, const char **people);
extern void *adw_shortcuts_dialog_new(void);
extern void adw_shortcuts_dialog_add(void *dialog, void *section);
extern void *adw_shortcuts_section_new(const char *title);
extern void adw_shortcuts_section_add(void *section, void *item);
extern void *adw_shortcuts_item_new(const char *title, const char *accelerator);
extern void *adw_preferences_dialog_new(void);
extern void adw_preferences_dialog_add(void *dialog, void *page);
extern void adw_preferences_dialog_set_search_enabled(void *dialog, int enabled);
extern void *adw_preferences_page_new(void);
extern void adw_preferences_page_add(void *page, void *group);
extern void *adw_preferences_group_new(void);
extern void adw_preferences_group_set_title(void *group, const char *title);
extern void adw_preferences_group_set_description(void *group, const char *description);
extern void adw_preferences_group_add(void *group, void *child);
extern void adw_preferences_group_remove(void *group, void *child);
extern void *adw_switch_row_new(void);
extern int adw_switch_row_get_active(void *row);
extern void adw_switch_row_set_active(void *row, int active);
extern void adw_preferences_row_set_title(void *row, const char *title);
extern void *adw_action_row_new(void);
extern void adw_action_row_set_subtitle(void *row, const char *subtitle);
extern const char *adw_action_row_get_subtitle(void *row);
extern void adw_action_row_add_suffix(void *row, void *widget);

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
    BloodGError *err = NULL;
    gboolean ok = g_file_trash(f, NULL, (void **)&err);
    if (!ok && err) {
        fprintf(stderr, "arbor: g_file_trash(%s) failed: %s\n",
                path ? path : "(null)", err->message ? err->message : "unknown");
        g_error_free(err);
    }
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

// Single-instance D-Bus forwarding.
static void *g_instance_conn = NULL;
static int g_instance_listening = 0;
static uint32_t g_instance_wake_tag = 0;
static char g_instance_path[ARBOR_PATH_CAP];
static int g_instance_ready = 0;

// Whole-row primary-click gesture.
static int g_row_clicks_installed = 0;
static uint32_t g_row_click_wake_tag = 0;
static char g_row_click_path[ARBOR_PATH_CAP];
static int g_row_click_ready = 0;

// Toast action ("Undo") and confirmation dialog state.
static int g_toast_action_registered = 0;
static int g_toast_action_pending = 0;
static uint32_t g_toast_wake_tag = 0;
static int g_confirm_pending = 0;
static uint32_t g_confirm_wake_tag = 0;

static GtkWidget *find_main_window(void) {
    if (g_main_window) return g_main_window;
    GListModel *model = gtk_window_get_toplevels();
    if (!model) return NULL;
    GtkWidget *window = (GtkWidget *)g_list_model_get_item(model, 0);
    if (window) g_main_window = window;
    return window;
}

static GtkWidget *find_toast_overlay(GtkWidget *root) {
    if (!root) return NULL;
    if (g_type_check_instance_is_a((void *)root, adw_toast_overlay_get_type())) return root;
    GtkWidget *child = gtk_widget_get_first_child(root);
    while (child) {
        GtkWidget *hit = find_toast_overlay(child);
        if (hit) return hit;
        child = gtk_widget_get_next_sibling(child);
    }
    return NULL;
}

static void copy_cstr(char *dst, size_t cap, const char *src) {
    if (!dst || cap == 0) return;
    size_t used = 0;
    if (src) {
        while (used + 1 < cap && src[used] != '\0') {
            dst[used] = src[used];
            used++;
        }
    }
    dst[used] = '\0';
}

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
    const char *tip = gtk_widget_get_tooltip_text(row);
    if (!tip || tip[0] == '\0') {
        return;
    }
    size_t used = 0;
    for (size_t i = 0; used + 1 < ARBOR_PATH_CAP && tip[i] != '\0'; i++) g_row_path[used++] = tip[i];
    g_row_path[used] = '\0';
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

// ---- Chart text overlay (ring center total + treemap item labels) ----
//
// blood-gtk v0.4.0's canvas command buffer has no text primitive. The Blood
// chart code packs label descriptors into a versioned byte buffer
// (src/charttext.blood); this section keeps the latest buffer and installs a
// one-shot draw-func wrapper on the "arbor-chart" GtkDrawingArea. The wrapper
// replays the frozen v0.4.0 vector command buffer (same 52-byte ABI and same
// Cairo calls as blood_gtk_shim.c) and then draws the labels in the identical
// 360x360 design coordinate space.
//
// Ownership: blood-gtk stores its BloodCanvasBuf both as GObject qdata and as
// the draw-func user_data with the same free. Replacing the draw func makes
// GTK invoke the old destroy immediately, so we steal the qdata first, detach
// the command array from the old struct, let the outgoing destroy free the
// struct, and install our own qdata-owned buffer with a NULL draw destroy.

#define ARBOR_TEXT_MAGIC 1095909972u
#define ARBOR_TEXT_VERSION 1u
#define ARBOR_TEXT_HEADER 16u
#define ARBOR_TEXT_RECORD 48u
#define ARBOR_TEXT_KIND_CENTER 0u
#define ARBOR_TEXT_KIND_ITEM 1u
#define ARBOR_TEXT_FLAG_ELLIPSIZE 0x100u

typedef uint32_t ArborGQuark;

typedef struct {
    uint32_t kind;
    uint32_t flags;
    float x, y, w, h, p0, p1, p2, r, g, b, a;
} ArborCanvasCmd;

_Static_assert(sizeof(ArborCanvasCmd) == 52, "ArborCanvasCmd ABI must match blood-gtk CanvasCmd");

typedef struct {
    ArborCanvasCmd *cmds;
    size_t len;
    size_t cap;
} ArborCanvasBuf;

typedef struct {
    double x_bearing;
    double y_bearing;
    double width;
    double height;
    double x_advance;
    double y_advance;
} ArborTextExtents;

extern ArborGQuark g_quark_from_string(const char *string);
extern void *g_object_get_qdata(void *object, ArborGQuark quark);
extern void g_object_set_qdata_full(void *object, ArborGQuark quark, void *data,
    void (*destroy)(void *data));
extern void *g_object_steal_qdata(void *object, ArborGQuark quark);

typedef void (*ArborChartDrawFunc)(void *area, void *cr, int width, int height, void *user_data);
extern void gtk_drawing_area_set_draw_func(void *area, ArborChartDrawFunc draw_func,
    void *user_data, void (*destroy)(void *data));

extern void cairo_set_source_rgba(void *cr, double red, double green, double blue, double alpha);
extern void cairo_paint(void *cr);
extern void cairo_set_line_width(void *cr, double width);
extern void cairo_set_line_cap(void *cr, int line_cap);
extern void cairo_new_path(void *cr);
extern void cairo_new_sub_path(void *cr);
extern void cairo_move_to(void *cr, double x, double y);
extern void cairo_line_to(void *cr, double x, double y);
extern void cairo_arc(void *cr, double cx, double cy, double radius, double angle1, double angle2);
extern void cairo_arc_negative(void *cr, double cx, double cy, double radius, double angle1, double angle2);
extern void cairo_close_path(void *cr);
extern void cairo_fill(void *cr);
extern void cairo_stroke(void *cr);
extern void cairo_select_font_face(void *cr, const char *family, int slant, int weight);
extern void cairo_set_font_size(void *cr, double size);
extern void cairo_text_extents(void *cr, const char *utf8, ArborTextExtents *extents);
extern void cairo_show_text(void *cr, const char *utf8);

static uint8_t *g_chart_text = NULL;
static size_t g_chart_text_len = 0;
static void *g_text_canvas = NULL;

static ArborGQuark arbor_canvas_quark(void) {
    static ArborGQuark quark = 0;
    if (quark == 0) quark = g_quark_from_string("blood_canvas_buf");
    return quark;
}

static void arbor_canvas_buf_free(void *p) {
    ArborCanvasBuf *buf = (ArborCanvasBuf *)p;
    if (!buf) return;
    free(buf->cmds);
    free(buf);
}

static uint32_t arbor_rd_u32(const uint8_t *p) {
    uint32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static float arbor_rd_f32(const uint8_t *p) {
    float v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static void arbor_round_rect(void *cr, double x, double y, double w, double h, double rad) {
    if (w <= 0.0 || h <= 0.0) return;
    double max_r = (w < h ? w : h) * 0.5;
    if (rad > max_r) rad = max_r;
    if (rad <= 0.0) {
        cairo_new_path(cr);
        cairo_move_to(cr, x, y);
        cairo_line_to(cr, x + w, y);
        cairo_line_to(cr, x + w, y + h);
        cairo_line_to(cr, x, y + h);
        cairo_close_path(cr);
        return;
    }
    const double half_pi = 1.5707963267948966;
    const double pi = 3.1415926535897932;
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - rad, y + rad, rad, -half_pi, 0.0);
    cairo_arc(cr, x + w - rad, y + h - rad, rad, 0.0, half_pi);
    cairo_arc(cr, x + rad, y + h - rad, rad, half_pi, pi);
    cairo_arc(cr, x + rad, y + rad, rad, pi, pi + half_pi);
    cairo_close_path(cr);
}

// Mirrors on_blood_canvas_draw in blood_gtk_shim.c v0.4.0 (kinds 0..4).
static void arbor_replay_cmds(void *cr, const ArborCanvasCmd *cmds, size_t count) {
    const double two_pi = 6.2831853071795865;
    for (size_t i = 0; i < count; i++) {
        const ArborCanvasCmd *c = &cmds[i];
        cairo_set_source_rgba(cr, (double)c->r, (double)c->g, (double)c->b, (double)c->a);
        if (c->kind == 0u) {
            cairo_paint(cr);
        } else if (c->kind == 1u) {
            arbor_round_rect(cr, (double)c->x, (double)c->y, (double)c->w, (double)c->h, (double)c->p0);
            if ((c->flags & 1u) != 0u) {
                cairo_fill(cr);
            } else {
                cairo_set_line_width(cr, (double)(c->p1 > 0.0f ? c->p1 : 1.5f));
                cairo_stroke(cr);
            }
        } else if (c->kind == 2u) {
            cairo_new_sub_path(cr);
            cairo_arc(cr, (double)c->x, (double)c->y, (double)c->w, 0.0, two_pi);
            if ((c->flags & 1u) != 0u) {
                cairo_fill(cr);
            } else {
                cairo_set_line_width(cr, (double)(c->p0 > 0.0f ? c->p0 : 1.5f));
                cairo_stroke(cr);
            }
        } else if (c->kind == 3u) {
            cairo_set_line_cap(cr, 1);
            cairo_set_line_width(cr, (double)(c->p0 > 0.0f ? c->p0 : 2.0f));
            cairo_move_to(cr, (double)c->x, (double)c->y);
            cairo_line_to(cr, (double)c->w, (double)c->h);
            cairo_stroke(cr);
        } else if (c->kind == 4u) {
            cairo_set_line_cap(cr, 1);
            cairo_set_line_width(cr, (double)(c->p2 > 0.0f ? c->p2 : 6.0f));
            cairo_new_sub_path(cr);
            cairo_arc(cr, (double)c->x, (double)c->y, (double)c->w, (double)c->p0, (double)c->p1);
            cairo_stroke(cr);
        }
    }
}

static size_t arbor_utf8_chars(const char *s) {
    size_t n = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        if ((*p & 0xC0u) != 0x80u) n++;
        p++;
    }
    return n;
}

// Copy the first `keep` whole UTF-8 characters into out (NUL-terminated).
static void arbor_utf8_prefix(const char *s, size_t keep, char *out, size_t cap) {
    size_t used = 0;
    size_t chars = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p && chars < keep) {
        unsigned char c = *p;
        size_t step = 1;
        if (c < 0x80u) step = 1;
        else if ((c >> 5) == 0x6u) step = 2;
        else if ((c >> 4) == 0xEu) step = 3;
        else if ((c >> 3) == 0x1Eu) step = 4;
        if (used + step + 1 > cap) break;
        for (size_t k = 0; k < step && p[k]; k++) out[used++] = (char)p[k];
        p += step;
        chars++;
    }
    out[used] = '\0';
}

// Ellipsize `text` to `max_w` Cairo units using the currently selected font.
// Writes the result into out; returns 0 when even the ellipsis does not fit.
static int arbor_ellipsize(void *cr, const char *text, double max_w, char *out, size_t cap) {
    if (!text || !out || cap < 4) return 0;
    size_t total = arbor_utf8_chars(text);
    for (size_t keep = total; keep >= 1; keep--) {
        char prefix[280];
        arbor_utf8_prefix(text, keep, prefix, sizeof(prefix));
        size_t plen = strlen(prefix);
        if (plen + 4 > cap) continue;
        memcpy(out, prefix, plen);
        memcpy(out + plen, "\xE2\x80\xA6", 4); // U+2026 + NUL
        ArborTextExtents ext;
        cairo_text_extents(cr, out, &ext);
        if (ext.width <= max_w) return 1;
        if (keep == 1) break;
    }
    if (cap >= 4) {
        memcpy(out, "\xE2\x80\xA6", 4);
        ArborTextExtents ext;
        cairo_text_extents(cr, out, &ext);
        return ext.width <= max_w ? 1 : 0;
    }
    return 0;
}

static void arbor_draw_texts(void *cr) {
    if (!g_chart_text || g_chart_text_len < ARBOR_TEXT_HEADER) return;
    uint32_t count = arbor_rd_u32(g_chart_text + 8);
    size_t table = ARBOR_TEXT_HEADER + (size_t)count * ARBOR_TEXT_RECORD;
    if (count > 4096u || table > g_chart_text_len) return;

    FILE *dump = NULL;
    const char *dump_path = getenv("ARBOR_CHART_TEXT_DUMP");
    if (dump_path && dump_path[0]) dump = fopen(dump_path, "w");
    if (dump) fprintf(dump, "count=%u\n", count);

    for (uint32_t i = 0; i < count; i++) {
        const uint8_t *rec = g_chart_text + ARBOR_TEXT_HEADER + (size_t)i * ARBOR_TEXT_RECORD;
        float fx = arbor_rd_f32(rec + 0);
        float fy = arbor_rd_f32(rec + 4);
        float fw = arbor_rd_f32(rec + 8);
        float fh = arbor_rd_f32(rec + 12);
        float ffont = arbor_rd_f32(rec + 16);
        float fr = arbor_rd_f32(rec + 20);
        float fg = arbor_rd_f32(rec + 24);
        float fb = arbor_rd_f32(rec + 28);
        float fa = arbor_rd_f32(rec + 32);
        uint32_t text_off = arbor_rd_u32(rec + 36);
        uint32_t text_len = arbor_rd_u32(rec + 40);
        uint32_t style = arbor_rd_u32(rec + 44);
        if ((size_t)text_off + text_len > g_chart_text_len || text_len == 0u || text_len > 255u) continue;

        char text[260];
        memcpy(text, g_chart_text + text_off, text_len);
        text[text_len] = '\0';

        double x = (double)fx, y = (double)fy, w = (double)fw, h = (double)fh;
        cairo_set_source_rgba(cr, (double)fr, (double)fg, (double)fb, (double)fa);

        if ((style & 0xFFu) == ARBOR_TEXT_KIND_CENTER) {
            double size = ffont > 0.0f ? (double)ffont : 14.0;
            const char *draw = text;
            char ell[320];
            ArborTextExtents ext;
            for (;;) {
                cairo_select_font_face(cr, "Inter", 0, 0);
                cairo_set_font_size(cr, size);
                cairo_text_extents(cr, draw, &ext);
                if (ext.width <= w - 8.0 && ext.height <= h - 4.0) break;
                if (size <= 9.0) {
                    if (arbor_ellipsize(cr, text, w - 8.0, ell, sizeof(ell))) {
                        draw = ell;
                        cairo_text_extents(cr, draw, &ext);
                    }
                    break;
                }
                size -= 0.5;
            }
            cairo_move_to(cr, x + (w - ext.width) / 2.0, y + (h + ext.height) / 2.0);
            cairo_show_text(cr, draw);
            if (dump) fprintf(dump, "center box=%.1f,%.1f %.1fx%.1f size=%.1f ink=%.2f,%.2f,%.2f text=%s\n",
                x, y, w, h, size, (double)fr, (double)fg, (double)fb, draw);
        } else {
            double max_w = w - 10.0;
            if (max_w < 16.0) continue;
            double size = ffont > 0.0f ? (double)ffont : 12.0;
            // Treemap labels use the context default sans, matching the
            // reference; only the ring center asks for Inter.
            cairo_set_font_size(cr, size);
            ArborTextExtents ext;
            cairo_text_extents(cr, text, &ext);
            const char *draw = text;
            char ell[320];
            if (ext.width > max_w) {
                if ((style & ARBOR_TEXT_FLAG_ELLIPSIZE) == 0u) continue;
                if (!arbor_ellipsize(cr, text, max_w, ell, sizeof(ell))) continue;
                draw = ell;
                cairo_text_extents(cr, draw, &ext);
            }
            cairo_move_to(cr, x + (w - ext.width) / 2.0, y + (h + ext.height) / 2.0);
            cairo_show_text(cr, draw);
            if (dump) fprintf(dump, "item rect=%.1f,%.1f %.1fx%.1f ink=%.2f,%.2f,%.2f text=%s\n",
                x, y, w, h, (double)fr, (double)fg, (double)fb, draw);
        }
    }
    if (dump) fclose(dump);
}

static void arbor_chart_draw(void *area, void *cr, int width, int height, void *user_data) {
    (void)width;
    (void)height;
    (void)user_data;
    ArborCanvasBuf *buf = (ArborCanvasBuf *)g_object_get_qdata(area, arbor_canvas_quark());
    if (buf && buf->cmds && buf->len > 0) arbor_replay_cmds(cr, buf->cmds, buf->len);
    arbor_draw_texts(cr);
}

static void on_text_canvas_destroy(void *widget, void *user_data) {
    (void)widget;
    (void)user_data;
    g_text_canvas = NULL;
}

static void chart_text_ensure(void *chart) {
    if (!chart || chart == g_text_canvas) return;
    ArborGQuark quark = arbor_canvas_quark();
    ArborCanvasBuf *mine = (ArborCanvasBuf *)calloc(1, sizeof(ArborCanvasBuf));
    if (!mine) return;
    ArborCanvasBuf *old = (ArborCanvasBuf *)g_object_steal_qdata(chart, quark);
    if (!old) {
        free(mine);
        return; // blood-gtk canvas qdata not ready; the 250 ms timer retries
    }
    ArborCanvasCmd *saved_cmds = old->cmds;
    size_t saved_len = old->len;
    size_t saved_cap = old->cap;
    // The outgoing draw closure owns `old` and frees the struct during
    // set_draw_func; detach the command array so it survives the swap.
    old->cmds = NULL;
    mine->cmds = saved_cmds;
    mine->len = saved_len;
    mine->cap = saved_cap;
    gtk_drawing_area_set_draw_func(chart, arbor_chart_draw, NULL, NULL);
    g_object_set_qdata_full(chart, quark, mine, arbor_canvas_buf_free);
    g_text_canvas = chart;
    g_signal_connect_data(chart, "destroy", (void (*)(void))on_text_canvas_destroy, NULL, NULL, 0);
    if (getenv("ARBOR_CHART_DEBUG")) {
        fprintf(stderr, "arbor chart-text: hooked canvas %p commands=%zu labels=%zu\n",
            chart, saved_len, g_chart_text_len);
    }
}

int32_t blood_gioextra_set_chart_text(const uint8_t *data, size_t len) {
    if (!data || len == 0) {
        free(g_chart_text);
        g_chart_text = NULL;
        g_chart_text_len = 0;
        return 1;
    }
    if (len < ARBOR_TEXT_HEADER) return 0;
    uint32_t magic = arbor_rd_u32(data);
    uint32_t version = arbor_rd_u32(data + 4);
    uint32_t count = arbor_rd_u32(data + 8);
    if (magic != ARBOR_TEXT_MAGIC || version != ARBOR_TEXT_VERSION) return 0;
    size_t need = ARBOR_TEXT_HEADER + (size_t)count * ARBOR_TEXT_RECORD;
    if (count > 4096u || need > len) return 0;
    uint8_t *copy = (uint8_t *)malloc(len);
    if (!copy) return 0;
    memcpy(copy, data, len);
    free(g_chart_text);
    g_chart_text = copy;
    g_chart_text_len = len;
    // Do not touch g_chart_widget here: it can briefly point at a canvas the
    // reconciler just destroyed. The 250 ms chart timer re-finds the live
    // widget and calls chart_text_ensure() with a valid pointer.
    return 1;
}

static int ensure_chart_gesture_cb(void *data) {
    (void)data;
    if (!g_main_window) return 1;
    GtkWidget *chart = find_widget_css(g_main_window, "arbor-chart");
    if (!chart) {
        g_chart_widget = NULL;
        return 1;
    }
    // Idempotent: installs the Cairo text wrapper once per canvas widget.
    chart_text_ensure(chart);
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

// ---- Single-instance forwarding ----

static void on_instance_open_signal(void *connection, const char *sender_name,
    const char *object_path, const char *interface_name, const char *signal_name,
    void *parameters, void *user_data) {
    (void)connection; (void)sender_name; (void)object_path;
    (void)interface_name; (void)signal_name; (void)user_data;
    const char *text = "";
    if (parameters) {
        g_variant_get((GVariant *)parameters, "(&s)", &text);
    }
    copy_cstr(g_instance_path, sizeof(g_instance_path), text);
    g_instance_ready = 1;
    if (g_instance_wake_tag != 0) (void)blood_gobj_idle_wake(g_instance_wake_tag, 0);
}

int32_t blood_gioextra_instance_claim(const char *name, const char *iface,
    const char *path, uint32_t wake_tag, const char *open_path) {
    if (!name || !iface || !path) return -1;
    if (!g_instance_conn) g_instance_conn = (void *)g_bus_get_sync(2, NULL, NULL);
    GDBusConnection *conn = (GDBusConnection *)g_instance_conn;
    if (!conn) return -1;
    GVariant *res = g_dbus_connection_call_sync(conn, "org.freedesktop.DBus",
        "/org/freedesktop/DBus", "org.freedesktop.DBus", "RequestName",
        g_variant_new("(su)", name, 4u), NULL, 0, 1000, NULL, NULL);
    uint32_t reply = 0u;
    if (!res) return -1;
    g_variant_get(res, "(u)", &reply);
    g_variant_unref(res);
    if (reply == 1u) {
        g_instance_wake_tag = wake_tag;
        if (!g_instance_listening) {
            g_dbus_connection_signal_subscribe(conn, NULL, iface, "Open", path,
                NULL, 0, on_instance_open_signal, NULL, NULL);
            g_instance_listening = 1;
        }
        return 1;
    }
    if (reply != 3u && reply != 2u && reply != 4u) return -1;
    if (!open_path) open_path = "";
    int ok = g_dbus_connection_emit_signal(conn, NULL, path, iface, "Open",
        g_variant_new("(s)", open_path), NULL);
    return ok ? 0 : -1;
}

int64_t blood_gioextra_take_instance_text(uint8_t *out, size_t cap) {
    if (!g_instance_ready || !out || cap == 0) return -1;
    size_t n = strlen(g_instance_path);
    if (n > cap) {
        g_instance_ready = 0;
        g_instance_path[0] = '\0';
        return -1;
    }
    memcpy(out, g_instance_path, n);
    g_instance_ready = 0;
    g_instance_path[0] = '\0';
    return (int64_t)n;
}

// ---- Toast with action button ----

static void on_toast_undo_activate(void *action, void *parameter, void *user_data) {
    (void)action; (void)parameter; (void)user_data;
    g_toast_action_pending = 1;
    if (g_toast_wake_tag != 0) (void)blood_gobj_idle_wake(g_toast_wake_tag, 0);
}

int32_t blood_gioextra_show_undo_toast(const char *title, uint32_t timeout_sec,
    const char *button_label, uint32_t wake_tag) {
    GtkWidget *win = find_main_window();
    if (!win || !title || !button_label) return 0;
    if (!g_toast_action_registered) {
        void *action = g_simple_action_new("undo-trash", NULL);
        if (!action) return 0;
        g_signal_connect_data(action, "activate", (void (*)(void))on_toast_undo_activate, NULL, NULL, 0);
        g_action_map_add_action((void *)win, action);
        g_toast_action_registered = 1;
    }
    g_toast_wake_tag = wake_tag;
    GtkWidget *overlay = find_toast_overlay(win);
    if (!overlay) return 0;
    uint64_t toast = adw_toast_new(title);
    if (!toast) return 0;
    adw_toast_set_timeout(toast, timeout_sec);
    adw_toast_set_priority(toast, 1);
    adw_toast_set_button_label(toast, button_label);
    adw_toast_set_action_name(toast, "win.undo-trash");
    adw_toast_overlay_add_toast((uint64_t)(uintptr_t)overlay, toast);
    return 1;
}

int32_t blood_gioextra_take_toast_action(void) {
    int32_t ready = g_toast_action_pending;
    g_toast_action_pending = 0;
    return ready;
}

// ---- Confirmation dialog (default action is Cancel) ----

static void on_confirm_response(void *dialog, const char *response, void *user_data) {
    (void)dialog; (void)user_data;
    if (response && strcmp(response, "confirm") == 0) {
        g_confirm_pending = 1;
        if (g_confirm_wake_tag != 0) (void)blood_gobj_idle_wake(g_confirm_wake_tag, 0);
    }
}

int32_t blood_gioextra_confirm_dialog(const char *heading, const char *body,
    const char *cancel_label, const char *confirm_label, uint32_t wake_tag) {
    GtkWidget *win = find_main_window();
    if (!win || !heading) return 0;
    g_confirm_wake_tag = wake_tag;
    g_confirm_pending = 0;
    void *dlg = adw_alert_dialog_new(heading, body ? body : "");
    if (!dlg) return 0;
    adw_alert_dialog_add_response(dlg, "cancel", cancel_label && cancel_label[0] ? cancel_label : "Cancel");
    adw_alert_dialog_add_response(dlg, "confirm", confirm_label && confirm_label[0] ? confirm_label : "Move to Trash");
    adw_alert_dialog_set_response_appearance(dlg, "confirm", 2);
    adw_alert_dialog_set_default_response(dlg, "cancel");
    adw_alert_dialog_set_close_response(dlg, "cancel");
    g_signal_connect_data(dlg, "response", (void (*)(void))on_confirm_response, NULL, NULL, 0);
    adw_dialog_present(dlg, (void *)win);
    return 1;
}

int32_t blood_gioextra_take_confirm(void) {
    int32_t ready = g_confirm_pending;
    g_confirm_pending = 0;
    return ready;
}

// ---- Whole-row click gesture ----

static void on_row_primary_press(GtkGesture *gesture, int n_press, double x, double y, void *user_data) {
    (void)n_press;
    GtkWidget *window = (GtkWidget *)user_data;
    if (!window) return;
    GtkWidget *cur = gtk_widget_pick(window, x, y, 0);
    GtkWidget *row = NULL;
    while (cur) {
        if (g_type_check_instance_is_a((void *)cur, gtk_button_get_type())) return;
        if (gtk_widget_has_css_class(cur, "arbor-start-row")
            || gtk_widget_has_css_class(cur, "arbor-row")) {
            row = cur;
            break;
        }
        cur = gtk_widget_get_parent(cur);
    }
    if (!row) return;
    const char *tip = gtk_widget_get_tooltip_text(row);
    if (!tip || tip[0] == '\0') {
        return;
    }
    copy_cstr(g_row_click_path, sizeof(g_row_click_path), tip);
    g_row_click_ready = 1;
    (void)gtk_gesture_set_state(gesture, 1);
    if (g_row_click_wake_tag != 0) (void)blood_gobj_idle_wake(g_row_click_wake_tag, 0);
}

int32_t blood_gioextra_install_row_clicks(uint32_t wake_tag) {
    g_row_click_wake_tag = wake_tag;
    if (g_row_clicks_installed) return 1;
    GtkWidget *window = find_main_window();
    if (!window) return 0;
    GtkGesture *gesture = gtk_gesture_click_new();
    if (gesture) {
        gtk_gesture_single_set_button(gesture, 1);
        gtk_event_controller_set_propagation_phase((GtkEventController *)gesture, 1);
        g_signal_connect_data(gesture, "pressed", (void (*)(void))on_row_primary_press, window, NULL, 0);
        gtk_widget_add_controller(window, (GtkEventController *)gesture);
    }
    g_row_clicks_installed = 1;
    return 1;
}

int64_t blood_gioextra_take_row_click(uint8_t *out, size_t cap) {
    if (!g_row_click_ready || !out || cap == 0) return -1;
    size_t n = strlen(g_row_click_path);
    if (n > cap) {
        g_row_click_ready = 0;
        g_row_click_path[0] = '\0';
        return -1;
    }
    memcpy(out, g_row_click_path, n);
    g_row_click_ready = 0;
    g_row_click_path[0] = '\0';
    return (int64_t)n;
}

int32_t blood_gioextra_set_window_title(const char *title) {
    GtkWidget *win = find_main_window();
    if (!win || !title) return 0;
    gtk_window_set_title(win, title);
    return 1;
}

int32_t blood_gioextra_present_window(void) {
    GtkWidget *win = find_main_window();
    if (!win) return 0;
    gtk_window_present(win);
    return 1;
}

// ---- Directory change monitor (live refresh) ----
//
// One non-recursive GFileMonitor on the scanned root. GIO already collapses
// some event bursts; we additionally fold a burst into a single wake with a
// short trailing timer so a build/checkout does not storm full rescans. The
// Blood side re-checks the refresh policy (result view, idle scanner) and
// throttles, then reconciles the viewed folder against the fresh tree.

static void *g_dir_monitor = NULL;
static unsigned int g_dir_debounce_src = 0;
static uint32_t g_dir_wake_tag = 0;

static int on_dir_change_settled(void *user_data) {
    (void)user_data;
    g_dir_debounce_src = 0;
    if (g_dir_wake_tag != 0) (void)blood_gobj_idle_wake(g_dir_wake_tag, 0);
    return 0; // one-shot source: G_SOURCE_REMOVE
}

static void on_dir_changed(void *monitor, void *file, void *other_file,
                           int event_type, void *user_data) {
    (void)monitor;
    (void)file;
    (void)other_file;
    (void)event_type;
    (void)user_data;
    if (g_dir_wake_tag == 0) return;
    if (g_dir_debounce_src != 0) {
        (void)g_source_remove(g_dir_debounce_src);
        g_dir_debounce_src = 0;
    }
    g_dir_debounce_src = g_timeout_add(350u, on_dir_change_settled, NULL);
}

static void dir_monitor_clear(void) {
    if (g_dir_debounce_src != 0) {
        (void)g_source_remove(g_dir_debounce_src);
        g_dir_debounce_src = 0;
    }
    if (g_dir_monitor) {
        (void)g_file_monitor_cancel(g_dir_monitor);
        g_object_unref(g_dir_monitor);
        g_dir_monitor = NULL;
    }
}

// Start (or replace) the watched directory. An empty path only clears the
// current watch. Returns 1 when a watch is active or was intentionally
// cleared, 0 when GIO could not monitor the path; the app then relies on the
// manual Refresh action and the post-trash/undo rescans.
int32_t blood_gioextra_watch_directory(const char *path, uint32_t wake_tag) {
    dir_monitor_clear();
    g_dir_wake_tag = wake_tag;
    if (!path || !*path) return 1;

    GFile *f = g_file_new_for_path(path);
    if (!f) return 0;

    BloodGError *err = NULL;
    void *mon = g_file_monitor_directory(f, 0 /* G_FILE_MONITOR_NONE */, NULL, (void **)&err);
    g_object_unref(f);
    if (!mon) {
        if (err) {
            fprintf(stderr, "arbor: directory monitor unavailable for %s: %s\n",
                    path, err->message ? err->message : "unknown");
            g_error_free(err);
        }
        return 0;
    }
    if (err) g_error_free(err);

    g_dir_monitor = mon;
    g_signal_connect_data(mon, "changed", (void (*)(void))on_dir_changed, NULL, NULL, 0);
    return 1;
}

int32_t blood_gioextra_watch_cancel(void) {
    dir_monitor_clear();
    return 1;
}
// ====================================================================// Native Preferences / About / Keyboard Shortcuts dialogs and the folder
// chooser with the "Recursively analyze mount points" checkbox.
//
// The declarative adw.app host owns the main window only; these secondary
// surfaces are built imperatively here (same pattern as the confirm dialog).
// Every GTK callback runs on the GTK main thread, which is the same thread
// Blood's event loop polls from, so the event queues need no locking. Events
// are enqueued and the matching Blood wake tag is pinged; Blood drains them
// with the *_take helpers.
// ====================================================================
#define ARBOR_PREF_EV_CAP 64u
#define ARBOR_DIALOG_PATH_CAP 4096u

enum {
    PREF_EV_CHART = 1,
    PREF_EV_CACHE = 2,
    PREF_EV_RECURSIVE = 3,
    PREF_EV_IGNORE_ADD = 4,
    PREF_EV_IGNORE_REMOVE = 5
};

// GtkFileChooserAction / GFileType / GtkAlign / GtkOrientation / keyvals used
// below are stable integer constants from the GTK headers.
enum {
    ARBOR_ORIENTATION_HORIZONTAL = 0,
    ARBOR_ORIENTATION_VERTICAL = 1,
    ARBOR_ALIGN_CENTER = 3,
    ARBOR_FILE_CHOOSER_SELECT_FOLDER = 2,
    ARBOR_FILE_TYPE_DIRECTORY = 2,
    ARBOR_KEY_ESCAPE = 0xff1b
};

typedef struct {
    int kind;
    int value;
    char path[ARBOR_DIALOG_PATH_CAP];
} ArborPrefEvent;

static ArborPrefEvent g_pref_ev[ARBOR_PREF_EV_CAP];
static unsigned g_pref_head = 0;
static unsigned g_pref_tail = 0;
static uint32_t g_pref_wake_tag = 0;
static void *g_prefs_dialog = NULL;
static void *g_ignore_group = NULL;

static void *g_about_dialog = NULL;
static void *g_shortcuts_dialog = NULL;

static void *g_folder_win = NULL;
static void *g_folder_chooser = NULL;
static void *g_folder_check = NULL;
static uint32_t g_folder_wake_tag = 0;
static int g_folder_purpose = 0; // 0 = scan folder, 1 = ignore location
static int g_folder_status = 0;  // 1 = chosen directory, 2 = invalid path
static int g_folder_recursive = 0;
static char g_folder_path[ARBOR_DIALOG_PATH_CAP];

static void pref_event_push(int kind, int value, const char *path) {
    unsigned next = (g_pref_tail + 1u) % ARBOR_PREF_EV_CAP;
    if (next == g_pref_head) return; // queue full: drop the newest event
    g_pref_ev[g_pref_tail].kind = kind;
    g_pref_ev[g_pref_tail].value = value;
    copy_cstr(g_pref_ev[g_pref_tail].path, ARBOR_DIALOG_PATH_CAP, path);
    g_pref_tail = next;
}

static void pref_wake(void) {
    if (g_pref_wake_tag != 0) (void)blood_gobj_idle_wake(g_pref_wake_tag, 0);
}

static void on_pref_switch_notify(void *row, void *pspec, void *user_data) {
    (void)pspec;
    int kind = (int)(intptr_t)user_data;
    int active = adw_switch_row_get_active(row) ? 1 : 0;
    pref_event_push(kind, active, NULL);
    pref_wake();
}

static void on_ignore_remove_clicked(void *button, void *user_data) {
    (void)button;
    void *row = user_data;
    if (!row) return;
    // Copy the path before removing the row: removal destroys the row and its
    // subtitle string.
    char path_copy[ARBOR_DIALOG_PATH_CAP];
    copy_cstr(path_copy, sizeof(path_copy), adw_action_row_get_subtitle(row));
    if (g_ignore_group) adw_preferences_group_remove(g_ignore_group, row);
    pref_event_push(PREF_EV_IGNORE_REMOVE, 0, path_copy);
    pref_wake();
}

static void ignore_row_add(const char *path) {
    if (!g_ignore_group || !path || path[0] == '\0') return;
    void *row = adw_action_row_new();
    if (!row) return;
    const char *base = strrchr(path, '/');
    base = (base && base[1] != '\0') ? base + 1 : path;
    adw_preferences_row_set_title(row, base);
    adw_action_row_set_subtitle(row, path);
    void *remove = gtk_button_new_from_icon_name("user-trash-symbolic");
    if (remove) {
        gtk_widget_add_css_class(remove, "flat");
        gtk_widget_set_tooltip_text(remove, "Remove");
        gtk_widget_set_valign(remove, ARBOR_ALIGN_CENTER);
        g_signal_connect_data(remove, "clicked", (void (*)(void))on_ignore_remove_clicked,
            row, NULL, 0);
        adw_action_row_add_suffix(row, remove);
    }
    adw_preferences_group_add(g_ignore_group, row);
}

static void on_prefs_closed(void *dialog, void *user_data) {
    (void)dialog;
    (void)user_data;
    g_prefs_dialog = NULL;
    g_ignore_group = NULL;
}

static void on_about_closed(void *dialog, void *user_data) {
    (void)dialog;
    (void)user_data;
    g_about_dialog = NULL;
}

static void on_shortcuts_closed(void *dialog, void *user_data) {
    (void)dialog;
    (void)user_data;
    g_shortcuts_dialog = NULL;
}

// ---- Folder chooser -------------------------------------------------------

static void chooser_clear_globals(void) {
    g_folder_win = NULL;
    g_folder_chooser = NULL;
    g_folder_check = NULL;
}

static void chooser_destroy(void) {
    void *win = g_folder_win;
    chooser_clear_globals();
    if (win) gtk_window_destroy(win);
}

static int chooser_on_close_request(void *win, void *user_data) {
    (void)win;
    (void)user_data;
    // Close button / Escape dismissal is a cancellation: no outcome is delivered.
    chooser_clear_globals();
    return 0; // allow the window to close
}

static void chooser_on_destroy(void *win, void *user_data) {
    (void)user_data;
    if (win == g_folder_win) chooser_clear_globals();
}

static void chooser_on_cancel(void *button, void *user_data) {
    (void)button;
    (void)user_data;
    if (g_folder_win) gtk_window_close(g_folder_win);
}

static void chooser_on_open(void *button, void *user_data) {
    (void)button;
    (void)user_data;
    void *chooser = g_folder_chooser;
    void *file = chooser ? gtk_file_chooser_get_file(chooser) : NULL;
    char *path = file ? g_file_get_path(file) : NULL;
    int recursive = g_folder_check && gtk_check_button_get_active(g_folder_check) ? 1 : 0;
    if (path && path[0] != '\0') {
        int file_type = g_file_query_file_type(file, 0, NULL);
        g_folder_status = (file_type == ARBOR_FILE_TYPE_DIRECTORY) ? 1 : 2;
        g_folder_recursive = recursive;
        copy_cstr(g_folder_path, sizeof(g_folder_path), path);
        if (g_folder_wake_tag != 0) (void)blood_gobj_idle_wake(g_folder_wake_tag, 0);
    }
    if (path) g_free(path);
    if (file) g_object_unref(file);
    chooser_destroy();
}

static int chooser_on_key_pressed(void *controller, unsigned int keyval, unsigned int keycode,
    unsigned int state, void *user_data) {
    (void)controller;
    (void)keycode;
    (void)state;
    (void)user_data;
    // The location entry consumes the first Escape (closes the entry); this
    // bubble-phase handler only sees it when the entry did not claim it.
    if (keyval == ARBOR_KEY_ESCAPE && g_folder_win) {
        gtk_window_close(g_folder_win);
        return 1;
    }
    return 0;
}

static void chooser_open(const char *title, int recursive, int purpose, uint32_t wake_tag) {
    if (g_folder_win) {
        gtk_window_present(g_folder_win);
        return;
    }
    void *parent = find_main_window();
    g_folder_wake_tag = wake_tag;
    g_folder_purpose = purpose;
    g_folder_status = 0;
    g_folder_recursive = recursive ? 1 : 0;
    g_folder_path[0] = '\0';

    void *win = gtk_window_new();
    if (!win) return;
    g_folder_win = win;
    gtk_window_set_title(win, title ? title : "Select Folder");
    gtk_window_set_modal(win, 1);
    gtk_window_set_default_size(win, 900, 600);
    if (parent) gtk_window_set_transient_for(win, parent);

    void *content = gtk_box_new(ARBOR_ORIENTATION_VERTICAL, 0);
    gtk_window_set_child(win, content);

    // GtkFileChooserWidget is deprecated in favour of GtkFileDialog, but only
    // the embedded widget permits the required mount-points checkbox.
    void *chooser = gtk_file_chooser_widget_new(ARBOR_FILE_CHOOSER_SELECT_FOLDER);
    g_folder_chooser = chooser;
    gtk_widget_set_vexpand(chooser, 1);
    gtk_box_append(content, chooser);

    gtk_box_append(content, gtk_separator_new(ARBOR_ORIENTATION_HORIZONTAL));

    void *bottom = gtk_box_new(ARBOR_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_margin_top(bottom, 12);
    gtk_widget_set_margin_bottom(bottom, 12);
    gtk_widget_set_margin_start(bottom, 12);
    gtk_widget_set_margin_end(bottom, 12);
    gtk_box_append(content, bottom);

    void *check = gtk_check_button_new_with_label("Recursively analyze mount points");
    g_folder_check = check;
    gtk_check_button_set_active(check, recursive ? 1 : 0);
    gtk_widget_set_valign(check, ARBOR_ALIGN_CENTER);
    gtk_box_append(bottom, check);

    void *spacer = gtk_box_new(ARBOR_ORIENTATION_HORIZONTAL, 0);
    gtk_widget_set_hexpand(spacer, 1);
    gtk_box_append(bottom, spacer);

    void *cancel = gtk_button_new_with_label("Cancel");
    gtk_widget_set_valign(cancel, ARBOR_ALIGN_CENTER);
    g_signal_connect_data(cancel, "clicked", (void (*)(void))chooser_on_cancel, NULL, NULL, 0);
    gtk_box_append(bottom, cancel);

    void *open = gtk_button_new_with_label("Open");
    gtk_widget_add_css_class(open, "suggested-action");
    gtk_widget_set_valign(open, ARBOR_ALIGN_CENTER);
    g_signal_connect_data(open, "clicked", (void (*)(void))chooser_on_open, NULL, NULL, 0);
    gtk_box_append(bottom, open);

    g_signal_connect_data(win, "close-request", (void (*)(void))chooser_on_close_request,
        NULL, NULL, 0);
    g_signal_connect_data(win, "destroy", (void (*)(void))chooser_on_destroy, NULL, NULL, 0);

    void *keys = gtk_event_controller_key_new();
    if (keys) {
        gtk_event_controller_set_propagation_phase(keys, 2); // GTK_PHASE_BUBBLE
        g_signal_connect_data(keys, "key-pressed", (void (*)(void))chooser_on_key_pressed,
            NULL, NULL, 0);
        gtk_widget_add_controller(win, keys);
    }

    gtk_window_present(win);
}

// ---- Public FFI: folder chooser ------------------------------------------

int32_t blood_gioextra_choose_folder(const char *title, int32_t recursive, int32_t purpose,
    uint32_t wake_tag) {
    chooser_open(title, recursive ? 1 : 0, purpose, wake_tag);
    return g_folder_win ? 1 : 0;
}

// Returns the selected path length, -1 when no result is pending. The scalar
// out-params carry purpose/status/checkbox state. One-shot: clears the result.
int64_t blood_gioextra_folder_take(int32_t *purpose, int32_t *status, int32_t *recursive,
    uint8_t *out, size_t cap) {
    if (g_folder_status == 0) return -1;
    if (purpose) *purpose = g_folder_purpose;
    if (status) *status = g_folder_status;
    if (recursive) *recursive = g_folder_recursive;
    size_t n = strlen(g_folder_path);
    if (out && cap) {
        size_t copy_n = n < cap ? n : cap - 1u;
        memcpy(out, g_folder_path, copy_n);
        out[copy_n] = 0;
    }
    int64_t result_len = (int64_t)n;
    g_folder_status = 0;
    g_folder_path[0] = '\0';
    return result_len;
}

// ---- Public FFI: preferences ---------------------------------------------

int32_t blood_gioextra_present_preferences(int32_t show_chart, int32_t cache_scans,
    int32_t recursive, uint32_t prefs_wake, uint32_t folder_wake) {
    void *win = find_main_window();
    if (!win) return 0;
    g_pref_wake_tag = prefs_wake;
    g_folder_wake_tag = folder_wake;
    if (g_prefs_dialog) {
        adw_dialog_present(g_prefs_dialog, win);
        return 1;
    }

    void *dlg = adw_preferences_dialog_new();
    if (!dlg) return 0;
    g_prefs_dialog = dlg;
    adw_dialog_set_title(dlg, "Preferences");
    adw_preferences_dialog_set_search_enabled(dlg, 0);
    g_signal_connect_data(dlg, "closed", (void (*)(void))on_prefs_closed, NULL, NULL, 0);

    void *page = adw_preferences_page_new();
    adw_preferences_dialog_add(dlg, page);

    void *chart_group = adw_preferences_group_new();
    adw_preferences_group_set_title(chart_group, "Chart");
    void *show_chart_row = adw_switch_row_new();
    adw_preferences_row_set_title(show_chart_row, "Show chart");
    adw_action_row_set_subtitle(show_chart_row,
        "Display the rings and treemap pane beside the item list");
    adw_switch_row_set_active(show_chart_row, show_chart ? 1 : 0);
    g_signal_connect_data(show_chart_row, "notify::active",
        (void (*)(void))on_pref_switch_notify, (void *)(intptr_t)PREF_EV_CHART, NULL, 0);
    adw_preferences_group_add(chart_group, show_chart_row);
    adw_preferences_page_add(page, chart_group);

    void *scan_group = adw_preferences_group_new();
    adw_preferences_group_set_title(scan_group, "Scanning");

    void *cache_row = adw_switch_row_new();
    adw_preferences_row_set_title(cache_row, "Cache scan results");
    adw_action_row_set_subtitle(cache_row,
        "Re-open recent folders instantly; Refresh re-scans without using the cache");
    adw_switch_row_set_active(cache_row, cache_scans ? 1 : 0);
    g_signal_connect_data(cache_row, "notify::active",
        (void (*)(void))on_pref_switch_notify, (void *)(intptr_t)PREF_EV_CACHE, NULL, 0);
    adw_preferences_group_add(scan_group, cache_row);

    void *recursive_row = adw_switch_row_new();
    adw_preferences_row_set_title(recursive_row, "Recursively analyze mount points");
    adw_action_row_set_subtitle(recursive_row, "Cross filesystem boundaries while scanning");
    adw_switch_row_set_active(recursive_row, recursive ? 1 : 0);
    g_signal_connect_data(recursive_row, "notify::active",
        (void (*)(void))on_pref_switch_notify, (void *)(intptr_t)PREF_EV_RECURSIVE, NULL, 0);
    adw_preferences_group_add(scan_group, recursive_row);

    adw_preferences_page_add(page, scan_group);

    void *ignore_group = adw_preferences_group_new();
    adw_preferences_group_set_title(ignore_group, "Locations to Ignore");
    adw_preferences_group_set_description(ignore_group, "Ignored locations are excluded from scans.");
    g_ignore_group = ignore_group;
    adw_preferences_page_add(page, ignore_group);

    adw_dialog_present(dlg, win);
    return 1;
}

int32_t blood_gioextra_prefs_add_ignore(const char *path) {
    if (!g_prefs_dialog || !g_ignore_group) return 0;
    ignore_row_add(path);
    return 1;
}

static void on_pref_add_location(void *button, void *user_data) {
    (void)button;
    (void)user_data;
    chooser_open("Select Location to Ignore", 0, 1, g_folder_wake_tag);
}

int32_t blood_gioextra_prefs_add_add_button(void) {
    if (!g_ignore_group) return 0;
    void *add = gtk_button_new_with_label("+ Add Location");
    if (!add) return 0;
    gtk_widget_add_css_class(add, "flat");
    gtk_widget_set_hexpand(add, 1);
    g_signal_connect_data(add, "clicked", (void (*)(void))on_pref_add_location, NULL, NULL, 0);
    adw_preferences_group_add(g_ignore_group, add);
    return 1;
}

// Drains one queued preferences event. Returns the path length (0 for switch
// events), -1 when the queue is empty. kind/value are scalar out-params.
int64_t blood_gioextra_prefs_take(int32_t *kind, int32_t *value, uint8_t *out, size_t cap) {
    if (g_pref_head == g_pref_tail) return -1;
    ArborPrefEvent *event = &g_pref_ev[g_pref_head];
    if (kind) *kind = event->kind;
    if (value) *value = event->value;
    size_t n = strlen(event->path);
    if (out && cap) {
        size_t copy_n = n < cap ? n : cap - 1u;
        memcpy(out, event->path, copy_n);
        out[copy_n] = 0;
    }
    g_pref_head = (g_pref_head + 1u) % ARBOR_PREF_EV_CAP;
    return (int64_t)n;
}

// ---- Public FFI: about ----------------------------------------------------

int32_t blood_gioextra_present_about(const char *version, const char *icon, const char *comments,
    const char *website, const char *issues, const char *credits, const char *legal) {
    void *win = find_main_window();
    if (!win) return 0;
    if (g_about_dialog) {
        adw_dialog_present(g_about_dialog, win);
        return 1;
    }
    void *about = adw_about_dialog_new();
    if (!about) return 0;
    g_about_dialog = about;
    g_signal_connect_data(about, "closed", (void (*)(void))on_about_closed, NULL, NULL, 0);

    adw_about_dialog_set_application_name(about, "Arbor");
    adw_about_dialog_set_application_icon(about, icon ? icon : "");
    adw_about_dialog_set_version(about, version ? version : "");
    adw_about_dialog_set_comments(about, comments ? comments : "");
    adw_about_dialog_set_developer_name(about, "hakergeniusz");
    if (website && website[0]) adw_about_dialog_set_website(about, website);
    if (issues && issues[0]) adw_about_dialog_set_issue_url(about, issues);
    if (credits && credits[0]) adw_about_dialog_add_link(about, "Credits", credits);
    if (legal && legal[0]) adw_about_dialog_add_link(about, "Legal", legal);
    static const char *kImplementationCredits[] = {
        "Team B - independent clean-room implementation", NULL
    };
    adw_about_dialog_add_credit_section(about, "Implementation", kImplementationCredits);

    adw_dialog_present(about, win);
    return 1;
}

// ---- Public FFI: keyboard shortcuts --------------------------------------

static void shortcuts_add_item(void *section, const char *title, const char *accelerator) {
    if (!section) return;
    void *item = adw_shortcuts_item_new(title, accelerator);
    if (item) adw_shortcuts_section_add(section, item);
}

static void *shortcuts_add_section(void *dialog, const char *title) {
    void *section = adw_shortcuts_section_new(title);
    if (section) adw_shortcuts_dialog_add(dialog, section);
    return section;
}

int32_t blood_gioextra_present_shortcuts(void) {
    void *win = find_main_window();
    if (!win) return 0;
    if (g_shortcuts_dialog) {
        adw_dialog_present(g_shortcuts_dialog, win);
        return 1;
    }
    void *dialog = adw_shortcuts_dialog_new();
    if (!dialog) return 0;
    g_shortcuts_dialog = dialog;
    g_signal_connect_data(dialog, "closed", (void (*)(void))on_shortcuts_closed, NULL, NULL, 0);

    void *section = shortcuts_add_section(dialog, "General");
    shortcuts_add_item(section, "Show Help", "F1");
    shortcuts_add_item(section, "Open Main Menu", "F10");
    shortcuts_add_item(section, "Quit", "<Ctrl>Q");
    shortcuts_add_item(section, "Show Keyboard Shortcuts", "<Ctrl>question");
    shortcuts_add_item(section, "Show Preferences", "<Ctrl>comma");

    section = shortcuts_add_section(dialog, "Scanning");
    shortcuts_add_item(section, "Scan Folder", "<Ctrl>O");
    shortcuts_add_item(section, "Refresh Current Location", "<Ctrl>R");

    section = shortcuts_add_section(dialog, "Item Actions");
    shortcuts_add_item(section, "Open Selected Item", "<Ctrl>Return");
    shortcuts_add_item(section, "Copy Path to Clipboard", "<Ctrl>C");
    shortcuts_add_item(section, "Move Selected Item to Trash", "<Ctrl>Delete");

    section = shortcuts_add_section(dialog, "Navigation");
    shortcuts_add_item(section, "Go Back", "Escape");
    shortcuts_add_item(section, "Move Selection", "Up Down");
    shortcuts_add_item(section, "Activate Selected Row", "Return space");
    shortcuts_add_item(section, "Open Item Context Menu", "<Shift>F10 Menu");

    adw_dialog_present(dialog, win);
    return 1;
}

// True while one of the imperatively presented secondary surfaces is open.
// Blood uses this to suppress main-window Escape/Back handling.
int32_t blood_gioextra_modal_is_open(void) {
    return (g_prefs_dialog || g_about_dialog || g_shortcuts_dialog || g_folder_win) ? 1 : 0;
}
