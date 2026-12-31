import 'dart:async';
import 'package:flutter/material.dart';
import 'package:shared_preferences/shared_preferences.dart';
import 'telemetry.dart';

void main() => runApp(const GenReadyApp());
class GenReadyApp extends StatelessWidget {
  const GenReadyApp({super.key});
  @override Widget build(BuildContext context) => MaterialApp(
    title:'GenReady',debugShowCheckedModeBanner:false,
    theme:ThemeData(useMaterial3:true,brightness:Brightness.dark,
      colorScheme:ColorScheme.fromSeed(seedColor:const Color(0xff65d99a),brightness:Brightness.dark),
      scaffoldBackgroundColor:const Color(0xff10181b)),
    home:const Monitor());
}
class Monitor extends StatefulWidget {
  const Monitor({super.key});
  @override State<Monitor> createState()=>_MonitorState();
}
class _MonitorState extends State<Monitor> with WidgetsBindingObserver {
  final _previewClock=Stopwatch()..start();
  Timer? _timer;
  Uri? _base;
  String _token='';
  Telemetry? _data;
  String _connection='Not connected', _commandMessage='';
  bool _preview=false,_busy=false,_sending=false,_active=true;
  int _generation=0;
  DateTime? _lastSeen;
  @override void initState() {
    super.initState();
    WidgetsBinding.instance.addObserver(this);
    _load();
    _timer=Timer.periodic(const Duration(seconds:2),(_)=>_refresh());
  }
  Future<void> _load() async {
    final settings=await SharedPreferences.getInstance();
    if(!mounted||_generation!=0)return;
    final raw=settings.getString('endpoint')??'';
    if(endpoint(raw)!=null) {
      setState(()=>_base=endpoint(raw));
      await _refresh();
    }
  }
  @override void didChangeAppLifecycleState(AppLifecycleState s) {
    _active=s==AppLifecycleState.resumed;
    if(!_active) {
      _generation++;
      setState((){_data=null;_busy=false;_connection='Paused';});
    } else { _refresh(); }
  }
  @override void dispose() {
    _generation++; _timer?.cancel(); WidgetsBinding.instance.removeObserver(this); super.dispose();
  }
  bool get _fresh => _data!=null && _lastSeen!=null &&
      DateTime.now().difference(_lastSeen!).inSeconds<6;
  Future<void> _refresh() async {
    if(!_active || _busy || _sending || !mounted) return;
    if(_preview) {
      setState((){_data=Telemetry.preview(_previewClock.elapsed.inSeconds);_lastSeen=DateTime.now();_connection='Preview';});
      return;
    }
    final base=_base;
    if(base==null)return;
    final generation=_generation;
    _busy=true;
    if(!_fresh) setState((){_data=null;_connection='Connecting';});
    try {
      final result=await LocalApi(base).status();
      if(mounted&&generation==_generation) setState((){_data=result;_lastSeen=DateTime.now();_connection='Connected';});
    } catch (_) {
      if(mounted&&generation==_generation) setState((){_data=null;_connection='Offline';});
    } finally { if(generation==_generation)_busy=false; }
  }
  void _switch({Uri? base,bool preview=false,String token=''}) {
    _generation++;
    setState((){_base=base;_preview=preview;_token=token;_data=null;_busy=false;
      _connection=preview?'Preview':base==null?'Not connected':'Connecting';_commandMessage='';_lastSeen=null;});
    _refresh();
  }
  Future<void> _settings() async {
    if(_sending)return;
    final address=TextEditingController(text:_base==null?'':'${_base!.host}${_base!.port==80?'':':${_base!.port}'}');
    final token=TextEditingController(text:_token);
    final result=await showDialog<({Uri? base,String token,bool preview})>(context:context,builder:(ctx){
      String? error;
      return StatefulBuilder(builder:(context,update)=>AlertDialog(
        title:const Text('Connect locally'),
        content:SingleChildScrollView(child:Column(mainAxisSize:MainAxisSize.min,crossAxisAlignment:CrossAxisAlignment.start,children:[
          const Text('Enter your genset ESP32’s private IPv4 address (and optional port). Your phone must be on the same trusted LAN.'),
          const SizedBox(height:12),
          TextField(controller:address,keyboardType:TextInputType.url,decoration:InputDecoration(labelText:'Generator address',hintText:'192.168.1.50',errorText:error)),
          const SizedBox(height:12),
          TextField(controller:token,obscureText:true,enableSuggestions:false,autocorrect:false,
            decoration:const InputDecoration(labelText:'Optional command token',helperText:'Simulation only; held in memory this session.')),
          const SizedBox(height:12),const Text('Prototype HTTP is not encrypted. Never expose this device to the internet.'),
        ])),
        actions:[
          TextButton(onPressed:()=>Navigator.pop(ctx),child:const Text('Cancel')),
          TextButton(onPressed:()=>Navigator.pop(ctx,(base:null,token:'',preview:true)),child:const Text('Preview')),
          FilledButton(onPressed:(){
            final base=endpoint(address.text);final secret=token.text.trim();
            if(base==null || secret.isNotEmpty&&!validToken(secret)) {update(()=>error='Private IPv4 / valid token required');return;}
            Navigator.pop(ctx,(base:base,token:secret,preview:false));
          },child:const Text('Connect')),
        ]));
    });
    address.dispose();token.dispose();
    if(result==null||!mounted)return;
    _switch(base:result.base,preview:result.preview,token:result.token);
    if(result.base!=null) {
      final prefs=await SharedPreferences.getInstance();
      final b=result.base!;
      await prefs.setString('endpoint','${b.host}:${b.port}');
    }
  }
  Future<void> _command(String action) async {
    final d=_data, base=_base, generation=_generation;
    if(_sending||!_fresh||d==null||base==null||!validToken(_token)||!d.allows(action))return;
    final yes=await showDialog<bool>(context:context,builder:(ctx)=>AlertDialog(
      title:Text('Request simulated $action?'),
      content:const Text('The genset ESP32 checks its observed status before accepting this request. No real engine or transfer equipment is controlled.'),
      actions:[TextButton(onPressed:()=>Navigator.pop(ctx,false),child:const Text('Cancel')),
        FilledButton(onPressed:()=>Navigator.pop(ctx,true),child:const Text('Confirm'))]));
    if(yes!=true||!mounted||generation!=_generation||!_fresh||_data?.allows(action)!=true||_sending)return;
    final secret=_token;
    _generation++;
    final g=_generation;
    setState((){_sending=true;_busy=false;_commandMessage='Sending one request…';});
    try {
      final message=await LocalApi(base).command(action,secret);
      if(mounted&&g==_generation)setState(()=>_commandMessage=message);
    } catch (_) {
      if(mounted&&g==_generation)setState(()=>_commandMessage='Response unavailable. Outcome unknown; check latest status before another request.');
    } finally {
      if(mounted){setState(()=>_sending=false);_refresh();}
    }
  }
  Widget _tile(String title,String value,String sub)=>Card(child:Padding(
    padding:const EdgeInsets.all(16),child:Column(crossAxisAlignment:CrossAxisAlignment.start,children:[
      Text(title,style:TextStyle(color:Colors.grey.shade400)),
      const SizedBox(height:6),Text(value,style:const TextStyle(fontSize:26,fontWeight:FontWeight.w600)),
      Text(sub,style:TextStyle(color:Colors.grey.shade400,fontSize:12))
    ])));
  Widget _section(String title, List<(String,String)> rows)=>Padding(padding:const EdgeInsets.only(top:20),child:Column(
    crossAxisAlignment:CrossAxisAlignment.start,children:[Text(title,style:Theme.of(context).textTheme.titleMedium),
      const SizedBox(height:8),Card(child:Column(children:rows.map((r)=>ListTile(dense:true,title:Text(r.$1),subtitle:Text(r.$2))).toList()))]));
  String _s(String key)=>_fresh?(_data?.text(key)??'—'):'—';
  String _v(String key)=>_fresh?(_data?.voltage(key)??'—'):'—';
  String _date(String key)=>_fresh?(_data?.date(key)??'—'):'—';
  @override Widget build(BuildContext context) {
    final data=_fresh?_data:null;
    final accent=Theme.of(context).colorScheme.primary;
    return Scaffold(appBar:AppBar(title:RichText(text:TextSpan(style:const TextStyle(fontSize:25,fontWeight:FontWeight.bold,color:Colors.white),children:[
      const TextSpan(text:'Gen'),TextSpan(text:'Ready',style:TextStyle(color:accent))])),actions:[
      IconButton(onPressed:_sending?null:_settings,icon:const Icon(Icons.settings),tooltip:'Connection and command token')]),
      body:SafeArea(child:ListView(padding:const EdgeInsets.all(16),children:[
        Row(children:[Icon(data!=null?Icons.wifi:Icons.wifi_off,color:data!=null?accent:Colors.amber),const SizedBox(width:8),
          Expanded(child:Text(_connection,style:const TextStyle(fontWeight:FontWeight.w600))),
          Text(_lastSeen==null?'': 'Last contact ${_lastSeen!.hour.toString().padLeft(2,'0')}:${_lastSeen!.minute.toString().padLeft(2,'0')}')]),
        const SizedBox(height:12),
        if(data==null||data.simulation) Card(child:Padding(padding:const EdgeInsets.all(14),child:Text(data==null?
          'No fresh telemetry. Connect to your local GenReady device.':'SIMULATION — readings and commands are not real equipment.',style:const TextStyle(color:Colors.amber)))),
        if(_base==null&&!_preview) FilledButton.icon(onPressed:_settings,icon:const Icon(Icons.link),label:const Text('Connect or preview')),
        const SizedBox(height:16),
        _tile('Engine',_s('engine').toUpperCase(),'Observed status • ${_s('source')}'),
        const SizedBox(height:10),
        LayoutBuilder(builder:(c,box){
          final wide=box.maxWidth>=360;
          final tiles=[_tile('Runtime',data?.runtime??'—','Tracked hours'),_tile('Starting battery',_v('starter_v'),'Minimum ${_v('starter_min_v')}'),
            _tile('Buffer bank',_v('buffer_v'),'Minimum ${_v('buffer_min_v')}'),_tile('AC L1 / L2',_v('l1_v'), 'L2: ${_v('l2_v')}')];
          return Wrap(spacing:10,runSpacing:10,children:tiles.map((w)=>SizedBox(width:wide?(box.maxWidth-10)/2:box.maxWidth,child:w)).toList());
        }),
        _section('Maintenance', [('Exercise status',_s('exercise_status')),('Interval (days)',_s('exercise_days')),('Last confirmed exercise',_date('last_exercise_epoch')),('Run observed',_s('observed_run')),('Storage healthy',_s('storage_ok'))]),
        _section('Diagnostics',[('Monitor version',_s('version')),('Source',_s('source')),('Calibrated',_s('calibrated')),('Boot ID',_s('boot_id')),('Genset clock',_date('clock_epoch')),('Runtime seconds',_s('runtime_seconds')),('L1 RMS',_v('l1_v')),('L2 RMS',_v('l2_v'))]),
        const SizedBox(height:20),Text('Local commands',style:Theme.of(context).textTheme.titleMedium),
        const SizedBox(height:8),Card(child:Padding(padding:const EdgeInsets.all(14),child:Column(crossAxisAlignment:CrossAxisAlignment.start,children:[
          Text('Mode: ${_s('command_mode')} • Precheck: ${_s('start_precheck')}'),
          Text('Enabled: ${_s('commands_enabled')} • Last command: ${_s('last_command')}'),
          const SizedBox(height:8),const Text('Live generator control is locked. Requests are sent to the local ESP32 only, after confirmation.'),
          const SizedBox(height:12),Wrap(spacing:8,runSpacing:8,children:[
            for(final a in ['start','stop','exercise']) OutlinedButton(
              onPressed:data?.allows(a)==true&&validToken(_token)&&!_sending&&_base!=null?()=>_command(a):null,
              child:Text(a=='start'?'Start':a=='stop'?'Stop':'Exercise'))]),
          if(_commandMessage.isNotEmpty) Padding(padding:const EdgeInsets.only(top:8),child:Text(_commandMessage)),
          if(!validToken(_token)) const Text('Enter the command token in Settings to enable simulation requests.'),
        ]))),
        if(data!=null)_section('All telemetry (raw)',data.values.entries.map((e)=>(e.key,data.text(e.key))).toList()),
        const SizedBox(height:18),const Text('Local network only • Not a safety controller',textAlign:TextAlign.center),
      ])));
  }
}
