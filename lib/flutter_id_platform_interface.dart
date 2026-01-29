import 'package:plugin_platform_interface/plugin_platform_interface.dart';

import 'flutter_id_method_channel.dart';

abstract class FlutterIdPlatform extends PlatformInterface {
  /// Constructs a FlutterIdPlatform.
  FlutterIdPlatform() : super(token: _token);

  static final Object _token = Object();

  static FlutterIdPlatform _instance = MethodChannelFlutterId();

  /// The default instance of [FlutterIdPlatform] to use.
  ///
  /// Defaults to [MethodChannelFlutterId].
  static FlutterIdPlatform get instance => _instance;

  /// Platform-specific implementations should set this with their own
  /// platform-specific class that extends [FlutterIdPlatform] when
  /// they register themselves.
  static set instance(FlutterIdPlatform instance) {
    PlatformInterface.verifyToken(instance, _token);
    _instance = instance;
  }

  Future<String?> getPlatformVersion() {
    throw UnimplementedError('platformVersion() has not been implemented.');
  }

  Future<String?> getDeviceId() {
    throw UnimplementedError('getDeviceId() has not been implemented.');
  }
}
