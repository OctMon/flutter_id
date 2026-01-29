import 'package:flutter_test/flutter_test.dart';
import 'package:flutter_id/flutter_id.dart';
import 'package:flutter_id/flutter_id_platform_interface.dart';
import 'package:flutter_id/flutter_id_method_channel.dart';
import 'package:plugin_platform_interface/plugin_platform_interface.dart';

class MockFlutterIdPlatform
    with MockPlatformInterfaceMixin
    implements FlutterIdPlatform {

  @override
  Future<String?> getPlatformVersion() => Future.value('42');

  @override
  Future<String?> getDeviceId() => Future.value('device-id-42');
}

void main() {
  final FlutterIdPlatform initialPlatform = FlutterIdPlatform.instance;

  test('$MethodChannelFlutterId is the default instance', () {
    expect(initialPlatform, isInstanceOf<MethodChannelFlutterId>());
  });

  test('getPlatformVersion', () async {
    FlutterId flutterIdPlugin = FlutterId();
    MockFlutterIdPlatform fakePlatform = MockFlutterIdPlatform();
    FlutterIdPlatform.instance = fakePlatform;

    expect(await flutterIdPlugin.getPlatformVersion(), '42');
  });
}
