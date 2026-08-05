import 'package:flutter/material.dart';
import '../services/bluetooth_service.dart';
import '../widgets/tachometer_gauge.dart';

class MotorView extends StatefulWidget {
  const MotorView({super.key});

  @override
  State<MotorView> createState() => _MotorViewState();
}

class _MotorViewState extends State<MotorView> {
  int _motorSpeed = 0; // 0 - 255
  final BluetoothService _btService = BluetoothService();

  void _sendMotorSpeed(int speed) {
    setState(() => _motorSpeed = speed.clamp(0, 255));
    _btService.sendMotorSpeed(_motorSpeed);
  }

  Widget _buildQuickButton(String label, int value, Color color, IconData icon) {
    final isSelected = _motorSpeed == value;

    return Expanded(
      child: GestureDetector(
        onTap: () => _sendMotorSpeed(value),
        child: Container(
          padding: const EdgeInsets.symmetric(vertical: 12),
          decoration: BoxDecoration(
            color: isSelected
                ? color.withOpacity(0.25)
                : const Color(0xFF191A26),
            borderRadius: BorderRadius.circular(14),
            border: Border.all(
              color: isSelected ? color : Colors.white.withOpacity(0.08),
              width: isSelected ? 1.5 : 1,
            ),
          ),
          child: Column(
            children: [
              Icon(icon, color: color, size: 20),
              const SizedBox(height: 4),
              Text(
                label,
                style: TextStyle(
                  color: isSelected ? Colors.white : Colors.white70,
                  fontSize: 11,
                  fontWeight: isSelected ? FontWeight.bold : FontWeight.w500,
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    final percentage = (_motorSpeed / 255.0) * 100.0;

    String statusText;
    Color statusColor;
    IconData statusIcon;

    if (_motorSpeed == 0) {
      statusText = "MOTOR DETENIDO";
      statusColor = const Color(0xFF9E9E9E);
      statusIcon = Icons.stop_circle_outlined;
    } else if (_motorSpeed < 85) {
      statusText = "VELOCIDAD BAJA (MODO ECO)";
      statusColor = const Color(0xFF00E676);
      statusIcon = Icons.eco_outlined;
    } else if (_motorSpeed < 190) {
      statusText = "REGIMEN MEDIO ACTIVO";
      statusColor = const Color(0xFF00E5FF);
      statusIcon = Icons.bolt;
    } else {
      statusText = "POTENCIA MAXIMA (TURBO)";
      statusColor = const Color(0xFFFF3366);
      statusIcon = Icons.local_fire_department;
    }

    return SingleChildScrollView(
      padding: const EdgeInsets.all(16),
      child: Column(
        children: [
          // Tarjeta del Tacómetro
          Container(
            width: double.infinity,
            padding: const EdgeInsets.symmetric(vertical: 24, horizontal: 16),
            decoration: BoxDecoration(
              color: const Color(0xFF171824),
              borderRadius: BorderRadius.circular(24),
              border: Border.all(color: Colors.white.withOpacity(0.08)),
              boxShadow: [
                BoxShadow(
                  color: statusColor.withOpacity(0.15),
                  blurRadius: 24,
                  spreadRadius: -4,
                ),
              ],
            ),
            child: Column(
              children: [
                TachometerGauge(
                  pwmValue: _motorSpeed,
                  size: 210,
                ),
                const SizedBox(height: 12),
                // Insignia de Estado
                Container(
                  padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 8),
                  decoration: BoxDecoration(
                    color: statusColor.withOpacity(0.15),
                    borderRadius: BorderRadius.circular(20),
                    border: Border.all(color: statusColor.withOpacity(0.5)),
                  ),
                  child: Row(
                    mainAxisSize: MainAxisSize.min,
                    children: [
                      Icon(statusIcon, color: statusColor, size: 16),
                      const SizedBox(width: 8),
                      Text(
                        statusText,
                        style: TextStyle(
                          color: statusColor,
                          fontSize: 12,
                          fontWeight: FontWeight.bold,
                          letterSpacing: 0.8,
                        ),
                      ),
                    ],
                  ),
                ),
              ],
            ),
          ),
          const SizedBox(height: 20),

          // Slider de Potencia PWM
          Container(
            padding: const EdgeInsets.all(18),
            decoration: BoxDecoration(
              color: const Color(0xFF191A26),
              borderRadius: BorderRadius.circular(20),
              border: Border.all(color: Colors.white.withOpacity(0.08)),
            ),
            child: Column(
              children: [
                Row(
                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                  children: [
                    const Row(
                      children: [
                        Icon(Icons.tune, color: Color(0xFF00E5FF), size: 18),
                        SizedBox(width: 8),
                        Text(
                          "Modulación PWM",
                          style: TextStyle(
                            fontWeight: FontWeight.bold,
                            fontSize: 15,
                            color: Colors.white,
                          ),
                        ),
                      ],
                    ),
                    Container(
                      padding: const EdgeInsets.symmetric(horizontal: 10, vertical: 4),
                      decoration: BoxDecoration(
                        color: statusColor.withOpacity(0.15),
                        borderRadius: BorderRadius.circular(10),
                        border: Border.all(color: statusColor.withOpacity(0.4)),
                      ),
                      child: Text(
                        "M:$_motorSpeed",
                        style: TextStyle(
                          color: statusColor,
                          fontWeight: FontWeight.bold,
                          fontSize: 13,
                          fontFamily: 'monospace',
                        ),
                      ),
                    ),
                  ],
                ),
                const SizedBox(height: 10),
                SliderTheme(
                  data: SliderTheme.of(context).copyWith(
                    activeTrackColor: statusColor,
                    inactiveTrackColor: statusColor.withOpacity(0.15),
                    thumbColor: Colors.white,
                    overlayColor: statusColor.withOpacity(0.25),
                  ),
                  child: Slider(
                    value: _motorSpeed.toDouble(),
                    min: 0,
                    max: 255,
                    onChanged: (val) {
                      _sendMotorSpeed(val.toInt());
                    },
                  ),
                ),
                Padding(
                  padding: const EdgeInsets.symmetric(horizontal: 10),
                  child: Row(
                    mainAxisAlignment: MainAxisAlignment.spaceBetween,
                    children: [
                      const Text("0% (0 PWM)", style: TextStyle(fontSize: 11, color: Colors.white38)),
                      Text(
                        "${percentage.toStringAsFixed(0)}%",
                        style: TextStyle(
                          fontSize: 12,
                          fontWeight: FontWeight.bold,
                          color: statusColor,
                        ),
                      ),
                      const Text("100% (255 PWM)", style: TextStyle(fontSize: 11, color: Colors.white38)),
                    ],
                  ),
                ),
              ],
            ),
          ),
          const SizedBox(height: 20),

          // Botones de Acceso Rápido
          Row(
            children: [
              _buildQuickButton("Stop", 0, const Color(0xFFFF5252), Icons.power_settings_new),
              const SizedBox(width: 8),
              _buildQuickButton("25%", 64, const Color(0xFF00E676), Icons.eco),
              const SizedBox(width: 8),
              _buildQuickButton("50%", 128, const Color(0xFF00E5FF), Icons.speed),
              const SizedBox(width: 8),
              _buildQuickButton("75%", 191, const Color(0xFFFFB300), Icons.offline_bolt),
              const SizedBox(width: 8),
              _buildQuickButton("Turbo", 255, const Color(0xFFFF3366), Icons.rocket_launch),
            ],
          ),
          const SizedBox(height: 24),
        ],
      ),
    );
  }
}
