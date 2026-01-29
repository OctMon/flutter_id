import Flutter
import UIKit
import UICKeyChainStore

public class FlutterIdPlugin: NSObject, FlutterPlugin {
  public static func register(with registrar: FlutterPluginRegistrar) {
    let channel = FlutterMethodChannel(name: "flutter_id", binaryMessenger: registrar.messenger())
    let instance = FlutterIdPlugin()
    registrar.addMethodCallDelegate(instance, channel: channel)
  }

  public func handle(_ call: FlutterMethodCall, result: @escaping FlutterResult) {
    switch call.method {
    case "getPlatformVersion":
      result("iOS " + UIDevice.current.systemVersion)
    case "getDeviceId":
      let keychain = UICKeyChainStore(service: "com.octmon.id")
      let key = "com.octmon.id/unique_id"
      var uuid = keychain[key]
      if uuid == nil || uuid?.isEmpty == true {
        uuid = UUID().uuidString
        keychain[key] = uuid
      }
      result(uuid)
    default:
      result(FlutterMethodNotImplemented)
    }
  }
}
