#include "include/flutter_id/flutter_id_plugin_c_api.h"

#include <flutter/plugin_registrar_windows.h>

#include "flutter_id_plugin.h"

void FlutterIdPluginCApiRegisterWithRegistrar(
    FlutterDesktopPluginRegistrarRef registrar) {
  flutter_id::FlutterIdPlugin::RegisterWithRegistrar(
      flutter::PluginRegistrarManager::GetInstance()
          ->GetRegistrar<flutter::PluginRegistrarWindows>(registrar));
}
