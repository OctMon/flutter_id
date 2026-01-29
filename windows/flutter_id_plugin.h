#ifndef FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_
#define FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>

#include <memory>

namespace flutter_id {

class FlutterIdPlugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(flutter::PluginRegistrarWindows* registrar);

  FlutterIdPlugin();

  ~FlutterIdPlugin() override;

  FlutterIdPlugin(const FlutterIdPlugin&) = delete;
  FlutterIdPlugin& operator=(const FlutterIdPlugin&) = delete;

 private:
  void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue>& method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
};

}  // namespace flutter_id

#endif  // FLUTTER_PLUGIN_FLUTTER_ID_PLUGIN_H_
