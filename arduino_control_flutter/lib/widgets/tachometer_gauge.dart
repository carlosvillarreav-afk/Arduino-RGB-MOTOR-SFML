import 'dart:math';
import 'package:flutter/material.dart';

class TachometerGauge extends StatefulWidget {
  final int pwmValue; // 0 - 255
  final double size;

  const TachometerGauge({
    super.key,
    required this.pwmValue,
    this.size = 220,
  });

  @override
  State<TachometerGauge> createState() => _TachometerGaugeState();
}

class _TachometerGaugeState extends State<TachometerGauge>
    with SingleTickerProviderStateMixin {
  late AnimationController _fanController;

  @override
  void initState() {
    super.initState();
    _fanController = AnimationController(
      vsync: this,
      duration: const Duration(seconds: 1),
    )..repeat();
    _updateSpeed();
  }

  @override
  void didUpdateWidget(covariant TachometerGauge oldWidget) {
    super.didUpdateWidget(oldWidget);
    if (oldWidget.pwmValue != widget.pwmValue) {
      _updateSpeed();
    }
  }

  void _updateSpeed() {
    if (widget.pwmValue <= 0) {
      _fanController.stop();
    } else {
      // Período de rotación de 1.5s (lento) a 0.1s (turbo)
      final durationMs = (1500 - (widget.pwmValue / 255.0) * 1400).toInt();
      _fanController.duration = Duration(milliseconds: max(60, durationMs));
      if (!_fanController.isAnimating) {
        _fanController.repeat();
      }
    }
  }

  @override
  void dispose() {
    _fanController.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final percentage = (widget.pwmValue / 255.0) * 100.0;

    return SizedBox(
      width: widget.size,
      height: widget.size,
      child: Stack(
        alignment: Alignment.center,
        children: [
          // Fondo del dial con arco
          CustomPaint(
            size: Size(widget.size, widget.size),
            painter: _GaugePainter(
              fraction: widget.pwmValue / 255.0,
            ),
          ),
          // Hélice / Turbina animada
          AnimatedBuilder(
            animation: _fanController,
            builder: (context, child) {
              return Transform.rotate(
                angle: _fanController.value * 2 * pi,
                child: CustomPaint(
                  size: Size(widget.size * 0.45, widget.size * 0.45),
                  painter: _TurbineFanPainter(
                    speedFraction: widget.pwmValue / 255.0,
                  ),
                ),
              );
            },
          ),
          // Centro con lectura digital
          Positioned(
            bottom: widget.size * 0.14,
            child: Column(
              mainAxisSize: MainAxisSize.min,
              children: [
                Text(
                  "${percentage.toStringAsFixed(1)}%",
                  style: const TextStyle(
                    fontSize: 22,
                    fontWeight: FontWeight.bold,
                    color: Colors.white,
                    fontFamily: 'monospace',
                  ),
                ),
                Text(
                  "PWM: ${widget.pwmValue}",
                  style: const TextStyle(
                    fontSize: 12,
                    color: Color(0xFF00E5FF),
                    fontWeight: FontWeight.w600,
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

class _GaugePainter extends CustomPainter {
  final double fraction;

  _GaugePainter({required this.fraction});

  @override
  void paint(Canvas canvas, Size size) {
    final center = Offset(size.width / 2, size.height / 2);
    final radius = size.width * 0.42;

    const startAngle = 135.0 * (pi / 180.0);
    const sweepAngle = 270.0 * (pi / 180.0);

    // Track de fondo inactivo
    final bgPaint = Paint()
      ..color = const Color(0xFF222434)
      ..style = PaintingStyle.stroke
      ..strokeWidth = 14
      ..strokeCap = StrokeCap.round;

    canvas.drawArc(
      Rect.fromCircle(center: center, radius: radius),
      startAngle,
      sweepAngle,
      false,
      bgPaint,
    );

    // Arco activo con degradado (Cyan -> Verde -> Naranja -> Rojo)
    if (fraction > 0) {
      final activeSweep = sweepAngle * fraction.clamp(0.0, 1.0);
      final activePaint = Paint()
        ..shader = SweepGradient(
          startAngle: startAngle,
          endAngle: startAngle + sweepAngle,
          colors: const [
            Color(0xFF00E5FF),
            Color(0xFF00E676),
            Color(0xFFFFB300),
            Color(0xFFFF3366),
          ],
        ).createShader(Rect.fromCircle(center: center, radius: radius))
        ..style = PaintingStyle.stroke
        ..strokeWidth = 14
        ..strokeCap = StrokeCap.round;

      canvas.drawArc(
        Rect.fromCircle(center: center, radius: radius),
        startAngle,
        activeSweep,
        false,
        activePaint,
      );
    }

    // Ticks de escala
    final tickPaint = Paint()
      ..color = Colors.white24
      ..strokeWidth = 2;

    for (int i = 0; i <= 10; i++) {
      final tickAngle = startAngle + (sweepAngle * (i / 10.0));
      final p1 = Offset(
        center.dx + (radius - 18) * cos(tickAngle),
        center.dy + (radius - 18) * sin(tickAngle),
      );
      final p2 = Offset(
        center.dx + (radius - 10) * cos(tickAngle),
        center.dy + (radius - 10) * sin(tickAngle),
      );
      canvas.drawLine(p1, p2, tickPaint);
    }
  }

  @override
  bool shouldRepaint(covariant _GaugePainter oldDelegate) =>
      oldDelegate.fraction != fraction;
}

class _TurbineFanPainter extends CustomPainter {
  final double speedFraction;

  _TurbineFanPainter({required this.speedFraction});

  @override
  void paint(Canvas canvas, Size size) {
    final center = Offset(size.width / 2, size.height / 2);
    final bladeRadius = size.width / 2;

    Color bladeColor = speedFraction > 0.75
        ? const Color(0xFFFF3366)
        : speedFraction > 0.4
            ? const Color(0xFF00E5FF)
            : const Color(0xFF00E676);

    final bladePaint = Paint()
      ..color = bladeColor.withOpacity(0.85)
      ..style = PaintingStyle.fill;

    // Dibujar 4 aspas
    for (int i = 0; i < 4; i++) {
      final angle = (i * 90.0) * (pi / 180.0);
      final path = Path();
      path.moveTo(center.dx, center.dy);
      path.lineTo(
        center.dx + bladeRadius * cos(angle - 0.25),
        center.dy + bladeRadius * sin(angle - 0.25),
      );
      path.lineTo(
        center.dx + bladeRadius * cos(angle + 0.25),
        center.dy + bladeRadius * sin(angle + 0.25),
      );
      path.close();
      canvas.drawPath(path, bladePaint);
    }

    // Centro del motor
    final hubPaint = Paint()
      ..color = const Color(0xFF1E202F)
      ..style = PaintingStyle.fill;
    canvas.drawCircle(center, bladeRadius * 0.35, hubPaint);

    final rimPaint = Paint()
      ..color = Colors.white38
      ..style = PaintingStyle.stroke
      ..strokeWidth = 1.5;
    canvas.drawCircle(center, bladeRadius * 0.35, rimPaint);
  }

  @override
  bool shouldRepaint(covariant _TurbineFanPainter oldDelegate) =>
      oldDelegate.speedFraction != speedFraction;
}
