import 'dart:convert';
import 'dart:io';

/// Numeric private IPv4 addresses only, optional port; no DNS, redirects,
/// credentials, path, query, or public address. HTTP is an isolated-LAN
/// prototype transport, not confidential/authenticated transport.
Uri? endpoint(String input) {
  final match = RegExp(r'^(\d{1,3})\.(\d{1,3})\.(\d{1,3})\.(\d{1,3})(?::(\d{1,5}))?$')
      .firstMatch(input.trim());
  if (match == null) return null;
  final octets = List.generate(4, (i) => int.parse(match.group(i + 1)!));
  if (octets.any((n) => n > 255)) return null;
  final a = octets[0], b = octets[1];
  if (!(a == 10 || a == 172 && b >= 16 && b <= 31 || a == 192 && b == 168)) return null;
  final port = int.parse(match.group(5) ?? '80');
  if (port < 1 || port > 65535) return null;
  return Uri(scheme: 'http', host: octets.join('.'), port: port);
}

bool validToken(String token) =>
    RegExp(r'^[a-zA-Z0-9_-]{32,96}$').hasMatch(token);

class Telemetry {
  final Map<String, dynamic> values;
  Telemetry(this.values);
  factory Telemetry.decode(String body) {
    final decoded = jsonDecode(body);
    if (decoded is! Map<String, dynamic> ||
        !['simulation', 'monitor'].contains(decoded['source']) ||
        !['running', 'stopped', 'unknown'].contains(decoded['engine'])) {
      throw const FormatException('Incompatible telemetry');
    }
    return Telemetry(Map.unmodifiable(decoded));
  }
  bool get simulation => values['source'] == 'simulation';
  bool get commandEnabled =>
      simulation && values['command_mode'] == 'simulation' &&
      values['commands_enabled'] == true;
  bool allows(String action) => commandEnabled &&
      (action == 'stop' ? values['engine'] == 'running' :
       ['start', 'exercise'].contains(action) &&
       values['engine'] == 'stopped' && values['start_precheck'] == 'ready');
  String text(String key) {
    final v = values[key];
    return v == null ? 'Unavailable' : v is bool ? (v ? 'Yes' : 'No') :
      v is String ? v.replaceAll('_', ' ') : v.toString();
  }
  String voltage(String key) {
    final v = values[key];
    return v is num && v.isFinite ? '${v.toStringAsFixed(2)} V' : '—';
  }
  String get runtime {
    final v = values['runtime_seconds'];
    return v is num && v.isFinite && v >= 0 ? '${(v / 3600).toStringAsFixed(2)} h' : '—';
  }
  String date(String key) {
    final v = values[key];
    if (v is! num || !v.isFinite || v <= 0 || v > 4102444800) return 'Not available';
    return DateTime.fromMillisecondsSinceEpoch(v.toInt()*1000,isUtc:true)
        .toLocal().toString().substring(0,16);
  }
  static Telemetry preview(int elapsed) {
    final running = elapsed % 120 >= 60;
    return Telemetry({
      'version':'0.2.0-preview','source':'simulation','calibrated':false,
      'engine':running?'running':'stopped','boot_id':1,
      'runtime_seconds':462240+(elapsed~/120)*60+(running?elapsed%120-60:0),
      'starter_v':running?14.1:12.7,'buffer_v':running?28.0:25.6,
      'l1_v':running?120.1:0.0,'l2_v':running?119.8:0.0,
      'starter_min_v':12.7,'buffer_min_v':25.6,
      'clock_epoch':DateTime.now().millisecondsSinceEpoch~/1000,
      'last_exercise_epoch':0,'exercise_days':14,'exercise_status':'due',
      'storage_ok':false,'observed_run':false,'command_mode':'locked',
      'commands_enabled':false,'start_precheck':'preview_only','last_command':'none'
    });
  }
}

class LocalApi {
  final Uri base;
  LocalApi(this.base);
  Future<({int code, String body})> _request(String method,String path,
      {String? token,String? action}) async {
    final client = HttpClient()..connectionTimeout=const Duration(seconds:3);
    Future<({int code,String body})> run() async {
      final req = await client.openUrl(method,base.replace(path:path));
      req.followRedirects=false;
      req.headers.set(HttpHeaders.acceptHeader,'application/json');
      if(token!=null) req.headers.set(HttpHeaders.authorizationHeader,'Bearer $token');
      if(action!=null) {
        req.headers.contentType=ContentType.json;
        req.write(jsonEncode({'action':action}));
      }
      final response=await req.close();
      final bytes=<int>[];
      await for (final chunk in response) {
        if (bytes.length+chunk.length>8192) throw const FormatException('Response too large');
        bytes.addAll(chunk);
      }
      return (code:response.statusCode,body:utf8.decode(bytes));
    }
    try { return await run().timeout(const Duration(seconds:4)); }
    finally { client.close(force:true); }
  }
  Future<Telemetry> status() async {
    final r=await _request('GET','/api/status');
    if(r.code!=200) throw HttpException('HTTP ${r.code}');
    return Telemetry.decode(r.body);
  }
  /// Never retry this request automatically. If the response is lost, status
  /// must be refreshed and operator checks before attempting another action.
  Future<String> command(String action,String token) async {
    if(!validToken(token)||!['start','stop','exercise'].contains(action)) {
      throw const FormatException('Invalid command or token');
    }
    final r=await _request('POST','/api/command',token:token,action:action);
    final value=jsonDecode(r.body);
    final result=value is Map && value['result'] is String ? value['result'] as String : 'invalid response';
    if(r.code!=200) return 'Rejected (${r.code}): ${result.replaceAll('_',' ')}';
    return 'Accepted: ${result.replaceAll('_',' ')}';
  }
}
