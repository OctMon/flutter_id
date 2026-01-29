
import 'flutter_id_platform_interface.dart';

class FlutterId {
  Future<String?> getPlatformVersion() {
    return FlutterIdPlatform.instance.getPlatformVersion();
  }

  Future<String?> getDeviceId() {
    return FlutterIdPlatform.instance.getDeviceId();
  }
}
