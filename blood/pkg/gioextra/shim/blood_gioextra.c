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
