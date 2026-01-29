import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';

import 'flutter_id_platform_interface.dart';

/// An implementation of [FlutterIdPlatform] that uses method channels.
class MethodChannelFlutterId extends FlutterIdPlatform {
  /// The method channel used to interact with the native platform.
  @visibleForTesting
  final methodChannel = const MethodChannel('flutter_id');

  @override
  Future<String?> getPlatformVersion() async {
    final version = await methodChannel.invokeMethod<String>('getPlatformVersion');
    return version;
  }

  @override
  Future<String?> getDeviceId() async {
    final deviceId = await methodChannel.invokeMethod<String>('getDeviceId');
    return deviceId;
  }
}
