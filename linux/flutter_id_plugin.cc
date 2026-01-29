#include "include/flutter_id/flutter_id_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <gtk/gtk.h>
#include <sys/utsname.h>

#include <cstring>

struct _FlutterIdPlugin {
  GObject parent_instance;
};

G_DEFINE_TYPE(FlutterIdPlugin, flutter_id_plugin, g_object_get_type())

static void flutter_id_plugin_handle_method_call(
    FlutterIdPlugin* self,
    FlMethodCall* method_call) {
  g_autoptr(FlMethodResponse) response = nullptr;

  const gchar* method = fl_method_call_get_name(method_call);

  if (strcmp(method, "getPlatformVersion") == 0) {
    struct utsname uname_data = {};
    uname(&uname_data);

    g_autofree gchar* version =
        g_strdup_printf("Linux %s", uname_data.version);
    g_autoptr(FlValue) result = fl_value_new_string(version);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(result));
  } else if (strcmp(method, "getDeviceId") == 0) {
    FILE* rstream = nullptr;
    char buf[1024] = {0};
    rstream = popen("dmidecode -s system-uuid", "r");
    if (rstream != nullptr) {
      fread(buf, sizeof(char), sizeof(buf) - 1, rstream);
      pclose(rstream);
    }
    g_autofree gchar* device_id = g_strdup_printf("%s", buf);
    g_autoptr(FlValue) result = fl_value_new_string(device_id);
    response = FL_METHOD_RESPONSE(fl_method_success_response_new(result));
  } else {
    response = FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
  }

  fl_method_call_respond(method_call, response, nullptr);
}

static void flutter_id_plugin_dispose(GObject* object) {
  G_OBJECT_CLASS(flutter_id_plugin_parent_class)->dispose(object);
}

static void flutter_id_plugin_class_init(FlutterIdPluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose = flutter_id_plugin_dispose;
}

static void flutter_id_plugin_init(FlutterIdPlugin* self) {}

void flutter_id_plugin_register_with_registrar(
    FlutterPluginRegistrar* registrar) {
  FlutterIdPlugin* plugin = FLUTTER_ID_PLUGIN(
      g_object_new(flutter_id_plugin_get_type(), nullptr));

  g_autoptr(FlStandardMethodCodec) codec = fl_standard_method_codec_new();
  g_autoptr(FlMethodChannel) channel = fl_method_channel_new(
      fl_plugin_registrar_get_messenger(registrar), "flutter_id",
      FL_METHOD_CODEC(codec));
  fl_method_channel_set_method_call_handler(
      channel, flutter_id_plugin_handle_method_call, g_object_ref(plugin),
      g_object_unref);

  g_object_unref(plugin);
}
