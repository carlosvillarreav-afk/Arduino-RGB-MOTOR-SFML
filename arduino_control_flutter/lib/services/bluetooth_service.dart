import 'dart:async';
import 'dart:convert';
import 'dart:typed_data';
import 'package:flutter/foundation.dart';
import 'package:flutter_bluetooth_serial_ble/flutter_bluetooth_serial_ble.dart';
import 'package:permission_handler/permission_handler.dart';

enum ConnectionStatus {
  disconnected,
  connecting,
  connected,
  demoMode,
}

class BluetoothService extends ChangeNotifier {
  static final BluetoothService _instance = BluetoothService._internal();
  factory BluetoothService() => _instance;
  BluetoothService._internal();

  BluetoothConnection? _connection;
  ConnectionStatus _status = ConnectionStatus.demoMode;
  String? _connectedDeviceName = "Modo Demo";
  String? _connectedDeviceAddress;
  String _lastSentCommand = "Ninguno";
  DateTime _lastSendTime = DateTime.now();

  List<BluetoothDevice> _pairedDevices = [];
  bool _isScanning = false;

  ConnectionStatus get status => _status;
  bool get isConnected => _status == ConnectionStatus.connected;
  bool get isDemoMode => _status == ConnectionStatus.demoMode;
  bool get isConnecting => _status == ConnectionStatus.connecting;
  String? get connectedDeviceName => _connectedDeviceName;
  String? get connectedDeviceAddress => _connectedDeviceAddress;
  String get lastSentCommand => _lastSentCommand;
  List<BluetoothDevice> get pairedDevices => _pairedDevices;
  bool get isScanning => _isScanning;

  /// Solicita los permisos necesarios en Android 11, 12, 13 y 14+
  Future<bool> requestPermissions() async {
    if (kIsWeb) return true;

    Map<Permission, PermissionStatus> statuses = await [
      Permission.bluetooth,
      Permission.bluetoothScan,
      Permission.bluetoothConnect,
      Permission.location,
    ].request();

    bool allGranted = statuses.values.every(
      (status) => status.isGranted || status.isLimited,
    );
    return allGranted;
  }

  /// Inicializa el servicio y carga la lista de dispositivos emparejados
  Future<void> init() async {
    await requestPermissions();
    await refreshPairedDevices();
  }

  /// Actualiza la lista de dispositivos Bluetooth emparejados en el sistema
  Future<void> refreshPairedDevices() async {
    try {
      _isScanning = true;
      notifyListeners();

      _pairedDevices = await FlutterBluetoothSerial.instance.getBondedDevices();
      _isScanning = false;
      notifyListeners();
    } catch (e) {
      debugPrint("[BT SERVICE] Error al obtener dispositivos: $e");
      _isScanning = false;
      notifyListeners();
    }
  }

  /// Conecta a un dispositivo específico por su dirección MAC
  Future<bool> connectToDevice(BluetoothDevice device) async {
    try {
      _status = ConnectionStatus.connecting;
      _connectedDeviceName = device.name ?? "Dispositivo BT";
      _connectedDeviceAddress = device.address;
      notifyListeners();

      // Cerrar conexión anterior si existía
      await disconnect();

      _connection = await BluetoothConnection.toAddress(device.address).timeout(
        const Duration(seconds: 10),
      );

      _status = ConnectionStatus.connected;
      notifyListeners();

      // Escuchar desconexión remota
      _connection!.input?.listen((Uint8List data) {
        String response = utf8.decode(data);
        debugPrint("[ARDUINO RESPUESTA]: $response");
      }).onDone(() {
        debugPrint("[BT SERVICE] Desconexión remota detectada.");
        _handleDisconnect();
      });

      return true;
    } catch (e) {
      debugPrint("[BT SERVICE] Error al conectar a ${device.name}: $e");
      _status = ConnectionStatus.demoMode;
      _connectedDeviceName = "Modo Demo";
      notifyListeners();
      return false;
    }
  }

  /// Conecta automáticamente al módulo Arduino (BT04-A, HC-06 o HC-05)
  Future<bool> autoConnect() async {
    await refreshPairedDevices();

    // Buscar dispositivo por nombres conocidos o MAC
    BluetoothDevice? targetDevice;
    for (var d in _pairedDevices) {
      String name = (d.name ?? "").toUpperCase();
      if (name.contains("BT04") ||
          name.contains("HC-06") ||
          name.contains("HC-05") ||
          d.address.toUpperCase() == "98:DA:20:09:A6:D6") {
        targetDevice = d;
        break;
      }
    }

    if (targetDevice != null) {
      return await connectToDevice(targetDevice);
    } else if (_pairedDevices.isNotEmpty) {
      // Conectar al primer dispositivo emparejado si no hay coincidencia exacta
      return await connectToDevice(_pairedDevices.first);
    } else {
      _status = ConnectionStatus.demoMode;
      _connectedDeviceName = "Modo Demo (Sin BT)";
      notifyListeners();
      return false;
    }
  }

  /// Envía comando serie con control de flujo (Throttling ~30ms)
  Future<void> sendCommand(String command) async {
    final now = DateTime.now();
    if (now.difference(_lastSendTime).inMilliseconds < 25) {
      return; // Prevenir saturación del buffer de Arduino
    }
    _lastSendTime = now;
    _lastSentCommand = command.trim();

    if (_status == ConnectionStatus.connected && _connection != null && _connection!.isConnected) {
      try {
        _connection!.output.add(Uint8List.fromList(utf8.encode(command)));
        await _connection!.output.allSent;
      } catch (e) {
        debugPrint("[BT SERVICE] Error al enviar comando: $e");
        _handleDisconnect();
      }
    } else {
      debugPrint("[MODO DEMO ANDROID -> ENVIO SIMULADO]: $command");
    }
    notifyListeners();
  }

  /// Envía comando para control de LED RGB: "RGB:R,G,B\n"
  Future<void> sendRGB(int r, int g, int b) async {
    r = r.clamp(0, 255);
    g = g.clamp(0, 255);
    b = b.clamp(0, 255);
    await sendCommand("RGB:$r,$g,$b\n");
  }

  /// Envía comando para control de velocidad de Motor: "M:VALOR\n"
  Future<void> sendMotorSpeed(int speed) async {
    speed = speed.clamp(0, 255);
    await sendCommand("M:$speed\n");
  }

  /// Activa el modo de prueba / simulación
  void setDemoMode() {
    disconnect();
    _status = ConnectionStatus.demoMode;
    _connectedDeviceName = "Modo Demo";
    notifyListeners();
  }

  /// Desconecta el dispositivo actual
  Future<void> disconnect() async {
    if (_connection != null) {
      await _connection!.finish();
      _connection = null;
    }
    _status = ConnectionStatus.disconnected;
    notifyListeners();
  }

  void _handleDisconnect() {
    _connection = null;
    _status = ConnectionStatus.disconnected;
    _connectedDeviceName = "Desconectado";
    notifyListeners();
  }
}
