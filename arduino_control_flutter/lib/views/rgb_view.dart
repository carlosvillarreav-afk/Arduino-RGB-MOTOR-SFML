import 'dart:math';
import 'package:flutter/material.dart';
import '../services/bluetooth_service.dart';

class RgbView extends StatefulWidget {
  const RgbView({super.key});

  @override
  State<RgbView> createState() => _RgbViewState();
}

class _RgbViewState extends State<RgbView> {
  int _red = 185;
  int _green = 70;
  int _blue = 240;

  final BluetoothService _btService = BluetoothService();

  @override
  void initState() {
    super.initState();
    // Enviar color inicial
    _sendColor();
  }

  void _sendColor() {
    _btService.sendRGB(_red, _green, _blue);
  }

  void _applyPreset(int r, int g, int b) {
    setState(() {
      _red = r;
      _green = g;
      _blue = b;
    });
    _sendColor();
  }

  void _applyRandomColor() {
    final random = Random();
    setState(() {
      _red = random.nextInt(256);
      _green = random.nextInt(256);
      _blue = random.nextInt(256);
    });
    _sendColor();
  }

  String _toHex(int r, int g, int b) {
    return '#${r.toRadixString(16).padLeft(2, '0')}${g.toRadixString(16).padLeft(2, '0')}${b.toRadixString(16).padLeft(2, '0')}'
        .toUpperCase();
  }

  Widget _buildSlider({
    required String label,
    required int value,
    required Color color,
    required ValueChanged<double> onChanged,
  }) {
    return Container(
      margin: const EdgeInsets.only(bottom: 14),
      padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 12),
      decoration: BoxDecoration(
        color: const Color(0xFF191A26),
        borderRadius: BorderRadius.circular(16),
        border: Border.all(color: color.withOpacity(0.2)),
      ),
      child: Column(
        children: [
          Row(
            mainAxisAlignment: MainAxisAlignment.spaceBetween,
            children: [
              Row(
                children: [
                  Container(
                    width: 12,
                    height: 12,
                    decoration: BoxDecoration(
                      color: color,
                      shape: BoxShape.circle,
                      boxShadow: [
                        BoxShadow(
                          color: color.withOpacity(0.6),
                          blurRadius: 8,
                          spreadRadius: 1,
                        ),
                      ],
                    ),
                  ),
                  const SizedBox(width: 10),
                  Text(
                    label,
                    style: const TextStyle(
                      fontWeight: FontWeight.bold,
                      fontSize: 14,
                      color: Colors.white,
                    ),
                  ),
                ],
              ),
              Container(
                padding: const EdgeInsets.symmetric(horizontal: 10, vertical: 4),
                decoration: BoxDecoration(
                  color: color.withOpacity(0.15),
                  borderRadius: BorderRadius.circular(10),
                  border: Border.all(color: color.withOpacity(0.4)),
                ),
                child: Text(
                  "$value",
                  style: TextStyle(
                    color: color,
                    fontWeight: FontWeight.bold,
                    fontSize: 13,
                    fontFamily: 'monospace',
                  ),
                ),
              ),
            ],
          ),
          SliderTheme(
            data: SliderTheme.of(context).copyWith(
              activeTrackColor: color,
              inactiveTrackColor: color.withOpacity(0.15),
              thumbColor: Colors.white,
              overlayColor: color.withOpacity(0.25),
            ),
            child: Slider(
              value: value.toDouble(),
              min: 0,
              max: 255,
              onChanged: onChanged,
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildPresetChip(String name, int r, int g, int b) {
    final chipColor = Color.fromARGB(255, r, g, b);
    final isSelected = _red == r && _green == g && _blue == b;

    return GestureDetector(
      onTap: () => _applyPreset(r, g, b),
      child: Container(
        padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
        decoration: BoxDecoration(
          color: isSelected
              ? chipColor.withOpacity(0.25)
              : const Color(0xFF1A1B27),
          border: Border.all(
            color: isSelected ? chipColor : Colors.white.withOpacity(0.1),
            width: isSelected ? 1.5 : 1,
          ),
          borderRadius: BorderRadius.circular(12),
        ),
        child: Row(
          mainAxisSize: MainAxisSize.min,
          children: [
            Container(
              width: 10,
              height: 10,
              decoration: BoxDecoration(
                color: chipColor,
                shape: BoxShape.circle,
                border: Border.all(color: Colors.white30),
              ),
            ),
            const SizedBox(width: 8),
            Text(
              name,
              style: TextStyle(
                color: isSelected ? Colors.white : Colors.white70,
                fontSize: 12,
                fontWeight: isSelected ? FontWeight.bold : FontWeight.normal,
              ),
            ),
          ],
        ),
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    final currentColor = Color.fromARGB(255, _red, _green, _blue);
    final hexString = _toHex(_red, _green, _blue);

    return SingleChildScrollView(
      padding: const EdgeInsets.all(16),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          // Tarjeta de Previsualización de Color
          Container(
            width: double.infinity,
            padding: const EdgeInsets.all(20),
            decoration: BoxDecoration(
              color: const Color(0xFF171824),
              borderRadius: BorderRadius.circular(20),
              border: Border.all(color: Colors.white.withOpacity(0.08)),
              boxShadow: [
                BoxShadow(
                  color: currentColor.withOpacity(0.25),
                  blurRadius: 24,
                  spreadRadius: -4,
                ),
              ],
            ),
            child: Column(
              children: [
                Container(
                  height: 90,
                  width: double.infinity,
                  decoration: BoxDecoration(
                    color: currentColor,
                    borderRadius: BorderRadius.circular(16),
                    border: Border.all(color: Colors.white38, width: 1.5),
                    boxShadow: [
                      BoxShadow(
                        color: currentColor.withOpacity(0.5),
                        blurRadius: 16,
                        spreadRadius: 2,
                      ),
                    ],
                  ),
                  child: Center(
                    child: Container(
                      padding: const EdgeInsets.symmetric(horizontal: 14, vertical: 6),
                      decoration: BoxDecoration(
                        color: Colors.black.withOpacity(0.6),
                        borderRadius: BorderRadius.circular(20),
                      ),
                      child: Text(
                        hexString,
                        style: const TextStyle(
                          color: Colors.white,
                          fontWeight: FontWeight.bold,
                          letterSpacing: 1.5,
                          fontSize: 16,
                          fontFamily: 'monospace',
                        ),
                      ),
                    ),
                  ),
                ),
                const SizedBox(height: 14),
                Row(
                  mainAxisAlignment: MainAxisAlignment.spaceAround,
                  children: [
                    _buildInfoTag("RGB", "$_red, $_green, $_blue"),
                    _buildInfoTag("TRAMA", "RGB:$_red,$_green,$_blue"),
                  ],
                ),
              ],
            ),
          ),
          const SizedBox(height: 20),

          // Sliders de Canal
          _buildSlider(
            label: "Canal Rojo (R)",
            value: _red,
            color: const Color(0xFFFF3366),
            onChanged: (val) {
              setState(() => _red = val.toInt());
              _sendColor();
            },
          ),
          _buildSlider(
            label: "Canal Verde (G)",
            value: _green,
            color: const Color(0xFF00E676),
            onChanged: (val) {
              setState(() => _green = val.toInt());
              _sendColor();
            },
          ),
          _buildSlider(
            label: "Canal Azul (B)",
            value: _blue,
            color: const Color(0xFF2979FF),
            onChanged: (val) {
              setState(() => _blue = val.toInt());
              _sendColor();
            },
          ),
          const SizedBox(height: 12),

          // Paleta de Presets
          const Text(
            "Presets Rápidos",
            style: TextStyle(
              fontSize: 15,
              fontWeight: FontWeight.bold,
              color: Colors.white,
            ),
          ),
          const SizedBox(height: 10),
          Wrap(
            spacing: 8,
            runSpacing: 8,
            children: [
              _buildPresetChip("Apagar", 0, 0, 0),
              _buildPresetChip("Rojo", 255, 0, 0),
              _buildPresetChip("Verde", 0, 255, 0),
              _buildPresetChip("Azul", 0, 0, 255),
              _buildPresetChip("Amarillo", 255, 255, 0),
              _buildPresetChip("Cyan", 0, 255, 255),
              _buildPresetChip("Violeta", 185, 70, 240),
              _buildPresetChip("Naranja", 255, 100, 0),
              _buildPresetChip("Blanco", 255, 255, 255),
              GestureDetector(
                onTap: _applyRandomColor,
                child: Container(
                  padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
                  decoration: BoxDecoration(
                    gradient: const LinearGradient(
                      colors: [Colors.purpleAccent, Colors.cyanAccent],
                    ),
                    borderRadius: BorderRadius.circular(12),
                  ),
                  child: const Row(
                    mainAxisSize: MainAxisSize.min,
                    children: [
                      Icon(Icons.shuffle, size: 14, color: Colors.black),
                      SizedBox(width: 6),
                      Text(
                        "Aleatorio",
                        style: TextStyle(
                          color: Colors.black,
                          fontSize: 12,
                          fontWeight: FontWeight.bold,
                        ),
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
          const SizedBox(height: 24),
        ],
      ),
    );
  }

  Widget _buildInfoTag(String title, String value) {
    return Column(
      children: [
        Text(
          title,
          style: const TextStyle(fontSize: 10, color: Colors.white54, fontWeight: FontWeight.w600),
        ),
        const SizedBox(height: 2),
        Text(
          value,
          style: const TextStyle(
            fontSize: 13,
            fontWeight: FontWeight.bold,
            color: Color(0xFF00E5FF),
            fontFamily: 'monospace',
          ),
        ),
      ],
    );
  }
}
