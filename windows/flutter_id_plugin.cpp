#include "flutter_id_plugin.h"

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <windows.h>

#include <cstdio>
#include <memory>
#include <sstream>
#include <string>

namespace flutter_id {

FlutterIdPlugin::FlutterIdPlugin() = default;

FlutterIdPlugin::~FlutterIdPlugin() = default;

void FlutterIdPlugin::RegisterWithRegistrar(
    flutter::PluginRegistrarWindows* registrar) {
  auto channel = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
      registrar->messenger(), "flutter_id",
      &flutter::StandardMethodCodec::GetInstance());

  auto plugin = std::make_unique<FlutterIdPlugin>();

  channel->SetMethodCallHandler(
      [plugin_pointer = plugin.get()](const auto& call, auto result) {
        plugin_pointer->HandleMethodCall(call, std::move(result));
      });

  registrar->AddPlugin(std::move(plugin));
}

void FlutterIdPlugin::HandleMethodCall(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
  if (method_call.method_name().compare("getPlatformVersion") == 0) {
    std::ostringstream version_stream;
    version_stream << "Windows ";

    OSVERSIONINFOEXW osvi = {};
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXW);
    GetVersionExW(reinterpret_cast<OSVERSIONINFOW*>(&osvi));
    version_stream << osvi.dwMajorVersion << "." << osvi.dwMinorVersion
                   << "." << osvi.dwBuildNumber;

    result->Success(flutter::EncodableValue(version_stream.str()));
  } else if (method_call.method_name().compare("getDeviceId") == 0) {
    FILE* rstream = _popen("wmic csproduct get UUID", "r");
    if (rstream == nullptr) {
      result->Success(flutter::EncodableValue(std::string("")));
      return;
    }

    char buf[512] = {0};
    fread(buf, sizeof(char), sizeof(buf) - 1, rstream);
    _pclose(rstream);

    std::string device_id_result = buf;
    std::size_t pos = device_id_result.find("\n");
    std::string device_id = pos == std::string::npos
                                ? device_id_result
                                : device_id_result.substr(pos + 1);
    result->Success(flutter::EncodableValue(device_id));
  } else {
    result->NotImplemented();
  }
}

}  // namespace flutter_id
