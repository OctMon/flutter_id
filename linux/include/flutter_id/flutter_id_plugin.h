#ifndef FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_
#define FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_

#include <flutter_linux/flutter_linux.h>

G_BEGIN_DECLS

#define FLUTTER_ID_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), flutter_id_plugin_get_type(), \
                              FlutterIdPlugin))

typedef struct _FlutterIdPlugin FlutterIdPlugin;
typedef struct {
  GObjectClass parent_class;
} FlutterIdPluginClass;

GType flutter_id_plugin_get_type();

void flutter_id_plugin_register_with_registrar(FlutterPluginRegistrar* registrar);

G_END_DECLS

#endif  // FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_
