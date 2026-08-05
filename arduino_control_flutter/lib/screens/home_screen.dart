import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial_ble/flutter_bluetooth_serial_ble.dart';
import '../services/bluetooth_service.dart';
import '../views/rgb_view.dart';
import '../views/motor_view.dart';

class HomeScreen extends StatefulWidget {
  const HomeScreen({super.key});

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> with SingleTickerProviderStateMixin {
  late TabController _tabController;
  final BluetoothService _btService = BluetoothService();

  @override
  void initState() {
    super.initState();
    _tabController = TabController(length: 2, vsync: this);
    _btService.addListener(_onBtStateChanged);
  }

  @override
  void dispose() {
    _btService.removeListener(_onBtStateChanged);
    _tabController.dispose();
    super.dispose();
  }

  void _onBtStateChanged() {
    if (mounted) setState(() {});
  }

  void _showBluetoothModal() {
    _btService.refreshPairedDevices();

    showModalBottomSheet(
      context: context,
      backgroundColor: const Color(0xFF161722),
      shape: const RoundedRectangleBorder(
        borderRadius: BorderRadius.vertical(top: Radius.circular(24)),
      ),
      builder: (context) {
        return StatefulBuilder(
          builder: (context, setModalState) {
            return Padding(
              padding: const EdgeInsets.symmetric(horizontal: 20, vertical: 16),
              child: Column(
                mainAxisSize: MainAxisSize.min,
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  Center(
                    child: Container(
                      width: 40,
                      height: 4,
                      decoration: BoxDecoration(
                        color: Colors.white24,
                        borderRadius: BorderRadius.circular(2),
                      ),
                    ),
                  ),
                  const SizedBox(height: 16),
                  Row(
                    mainAxisAlignment: MainAxisAlignment.spaceBetween,
                    children: [
                      const Text(
                        "Dispositivos Bluetooth",
                        style: TextStyle(
                          fontSize: 18,
                          fontWeight: FontWeight.bold,
                          color: Colors.white,
                        ),
                      ),
                      IconButton(
                        icon: _btService.isScanning
                            ? const SizedBox(
                                width: 20,
                                height: 20,
                                child: CircularProgressIndicator(strokeWidth: 2),
                              )
                            : const Icon(Icons.refresh, color: Color(0xFF00E5FF)),
                        onPressed: () async {
                          await _btService.refreshPairedDevices();
                          setModalState(() {});
                        },
                      ),
                    ],
                  ),
                  const SizedBox(height: 12),
                  if (_btService.pairedDevices.isEmpty)
                    Container(
                      padding: const EdgeInsets.all(20),
                      decoration: BoxDecoration(
                        color: Colors.white.withOpacity(0.04),
                        borderRadius: BorderRadius.circular(16),
                      ),
                      child: const Center(
                        child: Text(
                          "No hay dispositivos emparejados.\nEmpareja tu BT04-A / HC-06 en los Ajustes de Android con el PIN 1234.",
                          textAlign: TextAlign.center,
                          style: TextStyle(color: Colors.white60, fontSize: 13),
                        ),
                      ),
                    )
                  else
                    Flexible(
                      child: ListView.builder(
                        shrinkWrap: true,
                        itemCount: _btService.pairedDevices.length,
                        itemBuilder: (context, index) {
                          final device = _btService.pairedDevices[index];
                          final isTarget = _btService.connectedDeviceAddress == device.address;

                          return Container(
                            margin: const EdgeInsets.only(bottom: 8),
                            decoration: BoxDecoration(
                              color: isTarget
                                  ? const Color(0xFF00E5FF).withOpacity(0.12)
                                  : Colors.white.withOpacity(0.04),
                              border: Border.all(
                                color: isTarget
                                    ? const Color(0xFF00E5FF)
                                    : Colors.white.withOpacity(0.08),
                              ),
                              borderRadius: BorderRadius.circular(14),
                            ),
                            child: ListTile(
                              leading: Icon(
                                Icons.bluetooth,
                                color: isTarget ? const Color(0xFF00E5FF) : Colors.white60,
                              ),
                              title: Text(
                                device.name ?? "Sin nombre",
                                style: TextStyle(
                                  fontWeight: isTarget ? FontWeight.bold : FontWeight.w500,
                                  color: Colors.white,
                                ),
                              ),
                              subtitle: Text(
                                device.address,
                                style: const TextStyle(color: Colors.white54, fontSize: 12),
                              ),
                              trailing: isTarget
                                  ? const Icon(Icons.check_circle, color: Color(0xFF00E676))
                                  : TextButton(
                                      child: const Text("Conectar"),
                                      onPressed: () async {
                                        Navigator.pop(context);
                                        await _btService.connectToDevice(device);
                                      },
                                    ),
                              onTap: () async {
                                Navigator.pop(context);
                                await _btService.connectToDevice(device);
                              },
                            ),
                          );
                        },
                      ),
                    ),
                  const SizedBox(height: 12),
                  Row(
                    children: [
                      Expanded(
                        child: OutlinedButton.icon(
                          icon: const Icon(Icons.videogame_asset_outlined),
                          label: const Text("Activar Modo Demo"),
                          style: OutlinedButton.styleFrom(
                            foregroundColor: const Color(0xFFFFB300),
                            side: const BorderSide(color: Color(0xFFFFB300)),
                            padding: const EdgeInsets.symmetric(vertical: 12),
                            shape: RoundedRectangleBorder(
                              borderRadius: BorderRadius.circular(12),
                            ),
                          ),
                          onPressed: () {
                            _btService.setDemoMode();
                            Navigator.pop(context);
                          },
                        ),
                      ),
                      const SizedBox(width: 10),
                      if (_btService.isConnected)
                        Expanded(
                          child: ElevatedButton.icon(
                            icon: const Icon(Icons.bluetooth_disabled),
                            label: const Text("Desconectar"),
                            style: ElevatedButton.styleFrom(
                              backgroundColor: Colors.redAccent.withOpacity(0.8),
                              foregroundColor: Colors.white,
                              padding: const EdgeInsets.symmetric(vertical: 12),
                              shape: RoundedRectangleBorder(
                                borderRadius: BorderRadius.circular(12),
                              ),
                            ),
                            onPressed: () {
                              _btService.disconnect();
                              Navigator.pop(context);
                            },
                          ),
                        ),
                    ],
                  ),
                  const SizedBox(height: 16),
                ],
              ),
            );
          },
        );
      },
    );
  }

  @override
  Widget build(BuildContext context) {
    Color statusColor;
    String statusText;
    IconData statusIcon;

    switch (_btService.status) {
      case ConnectionStatus.connected:
        statusColor = const Color(0xFF00E676);
        statusText = _btService.connectedDeviceName ?? "Conectado";
        statusIcon = Icons.bluetooth_connected;
        break;
      case ConnectionStatus.connecting:
        statusColor = const Color(0xFF00E5FF);
        statusText = "Conectando...";
        statusIcon = Icons.bluetooth_searching;
        break;
      case ConnectionStatus.demoMode:
        statusColor = const Color(0xFFFFB300);
        statusText = "Modo Demo";
        statusIcon = Icons.sensors_off;
        break;
      case ConnectionStatus.disconnected:
        statusColor = const Color(0xFFFF5252);
        statusText = "Desconectado";
        statusIcon = Icons.bluetooth_disabled;
        break;
    }

    return Scaffold(
      appBar: AppBar(
        title: Row(
          children: [
            Container(
              padding: const EdgeInsets.all(8),
              decoration: BoxDecoration(
                color: const Color(0xFF00E5FF).withOpacity(0.15),
                borderRadius: BorderRadius.circular(10),
              ),
              child: const Icon(
                Icons.memory,
                color: Color(0xFF00E5FF),
                size: 20,
              ),
            ),
            const SizedBox(width: 12),
            const Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Text(
                  "Arduino Control",
                  style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
                ),
                Text(
                  "Bluetooth SPP",
                  style: TextStyle(fontSize: 11, color: Colors.white54),
                ),
              ],
            ),
          ],
        ),
        actions: [
          GestureDetector(
            onTap: _showBluetoothModal,
            child: Container(
              margin: const EdgeInsets.only(right: 16),
              padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 6),
              decoration: BoxDecoration(
                color: statusColor.withOpacity(0.12),
                border: Border.all(color: statusColor.withOpacity(0.5)),
                borderRadius: BorderRadius.circular(20),
              ),
              child: Row(
                children: [
                  Icon(statusIcon, color: statusColor, size: 16),
                  const SizedBox(width: 6),
                  Text(
                    statusText,
                    style: TextStyle(
                      color: statusColor,
                      fontSize: 12,
                      fontWeight: FontWeight.bold,
                    ),
                  ),
                ],
              ),
            ),
          ),
        ],
        bottom: TabBar(
          controller: _tabController,
          indicatorColor: const Color(0xFF00E5FF),
          indicatorWeight: 3,
          labelColor: const Color(0xFF00E5FF),
          unselectedLabelColor: Colors.white54,
          labelStyle: const TextStyle(fontWeight: FontWeight.bold, fontSize: 14),
          tabs: const [
            Tab(
              icon: Icon(Icons.palette_outlined),
              text: "Control LED RGB",
            ),
            Tab(
              icon: Icon(Icons.speed),
              text: "Control de Motor",
            ),
          ],
        ),
      ),
      body: Column(
        children: [
          Expanded(
            child: TabBarView(
              controller: _tabController,
              children: const [
                RgbView(),
                MotorView(),
              ],
            ),
          ),
          // Barra de Estado Inferior
          Container(
            padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 10),
            decoration: BoxDecoration(
              color: const Color(0xFF14151F),
              border: Border(
                top: BorderSide(color: Colors.white.withOpacity(0.06)),
              ),
            ),
            child: Row(
              mainAxisAlignment: MainAxisAlignment.spaceBetween,
              children: [
                Row(
                  children: [
                    Container(
                      width: 8,
                      height: 8,
                      decoration: BoxDecoration(
                        color: _btService.isConnected
                            ? const Color(0xFF00E676)
                            : const Color(0xFFFFB300),
                        shape: BoxShape.circle,
                      ),
                    ),
                    const SizedBox(width: 8),
                    Text(
                      "TX: ${_btService.lastSentCommand}",
                      style: const TextStyle(
                        color: Colors.white70,
                        fontSize: 12,
                        fontFamily: 'monospace',
                      ),
                    ),
                  ],
                ),
                Text(
                  _btService.isConnected ? "9600 BAUD" : "SIMULADO",
                  style: TextStyle(
                    color: _btService.isConnected
                        ? const Color(0xFF00E5FF)
                        : Colors.white38,
                    fontSize: 10,
                    fontWeight: FontWeight.bold,
                  ),
                ),
              ],
            ),
          ),
        ],
      ),
    );
  }
}
