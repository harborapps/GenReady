import 'package:flutter_test/flutter_test.dart';
import 'package:genready/telemetry.dart';

void main() {
  test('endpoint restricted to private IPv4 and port',(){
    expect(endpoint('192.168.1.8:8080')?.port,8080);
    expect(endpoint('10.0.0.2')?.host,'10.0.0.2');
    for(final s in ['8.8.8.8','https://192.168.1.8','192.168.1.8/x','192.168.1.8:0','192.168.1.999','evil.example','192.168.1.8@evil.example']) {
      expect(endpoint(s),isNull,reason:s);
    }
  });
  test('null readings and invalid schema',(){
    final t=Telemetry.decode('{"source":"monitor","engine":"unknown","starter_v":null}');
    expect(t.voltage('starter_v'),'—');
    expect(t.commandEnabled,isFalse);
    expect(()=>Telemetry.decode('{"engine":"running"}'),throwsFormatException);
  });
  test('only explicit server simulation mode can issue requests',(){
    final t=Telemetry.decode('{"source":"simulation","engine":"stopped","command_mode":"simulation","commands_enabled":true,"start_precheck":"ready"}');
    expect(t.allows('start'),isTrue);expect(t.allows('exercise'),isTrue);expect(t.allows('stop'),isFalse);
    expect(Telemetry.preview(70).commandEnabled,isFalse);
    expect(validToken('short'),isFalse);
  });
}
