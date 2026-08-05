#!/bin/bash
IP=$(hostname -I | awk '{print $1}')
PORT=8080

echo "==================================================================="
echo "    SERVIDOR WEB APP MÓVIL PARA ANDROID (CONTROL ARDUINO BLUETOOTH)"
echo "==================================================================="
echo ""
echo "📱 Abre el navegador Chrome en tu teléfono Android y entra a:"
echo ""
echo "     👉  http://$IP:$PORT"
echo ""
echo "💡 (Asegúrate de que tu celular y tu PC estén conectados al mismo WiFi)"
echo "Presiona Ctrl+C para detener el servidor."
echo "==================================================================="

cd "$(dirname "$0")/arduino_web_app"
python3 -m http.server $PORT
