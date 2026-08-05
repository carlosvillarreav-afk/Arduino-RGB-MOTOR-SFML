#!/bin/bash
# =====================================================================
# SCRIPT DE ASISTENCIA Y CONEXIÓN BLUETOOTH PARA LINUX (FEDORA / UBUNTU)
# =====================================================================

echo "==================================================================="
echo "     BUSCADOR Y CONECTOR BLUETOOTH AUTOMATICO (HC-05 / HC-06)     "
echo "==================================================================="

# Asegurar que rfcomm esté instalado en Fedora / Linux
if ! command -v rfcomm &> /dev/null; then
    echo "[!] La herramienta 'rfcomm' no esta instalada en el sistema."
    echo "Instalando paquete 'bluez-deprecated'..."
    sudo dnf install -y bluez-deprecated || sudo apt-get install -y bluez-tools
fi

# Asegurar permisos dialout
sudo chmod 666 /dev/ttyUSB* /dev/rfcomm* 2>/dev/null

echo "[1/4] Buscando dispositivos Bluetooth cercanos (Espera 5 segundos)..."
echo "Asegurate de que el modulo HC-06/HC-05 tenga el LED parpadeando."
echo ""

# Escanear dispositivos durante 5 segundos
timeout 6s bluetoothctl scan on > /dev/null 2>&1

echo "[2/4] Dispositivos Bluetooth detectados:"
echo "-------------------------------------------------------------------"
DEVICES=$(bluetoothctl devices | grep -iE "BT04|HC-05|HC-06|BT|Arduino|[0-9A-F]{2}:[0-9A-F]{2}:[0-9A-F]{2}")

if [ -z "$DEVICES" ]; then
    echo "[!] No se detectaron dispositivos con nombre HC-05/HC-06/BT04 automaticamente."
    echo "Lista de todos los dispositivos Bluetooth en el sistema:"
    bluetoothctl devices
else
    echo "$DEVICES"
fi
echo "-------------------------------------------------------------------"
echo ""

# Solicitar la MAC al usuario o tomar la primera encontrada
DEFAULT_MAC=$(echo "$DEVICES" | grep -iE "BT04|HC-05|HC-06" | head -n 1 | awk '{print $2}')

if [ -n "$DEFAULT_MAC" ]; then
    echo ">> Se detecto automaticamente tu modulo con MAC: $DEFAULT_MAC"
    read -p "Presiona ENTER para conectar a $DEFAULT_MAC (o escribe otra MAC): " USER_MAC
    TARGET_MAC=${USER_MAC:-$DEFAULT_MAC}
else
    read -p "Ingresa la direccion MAC de tu modulo (ejemplo: 98:D3:31:F4:12:34): " TARGET_MAC
fi

if [ -z "$TARGET_MAC" ]; then
    echo "[ERROR] No se ingreso ninguna direccion MAC."
    exit 1
fi

echo ""
echo "[3/4] Emparejando con $TARGET_MAC (PIN por defecto: 1234)..."
(
  echo "pair $TARGET_MAC"
  sleep 3
  echo "trust $TARGET_MAC"
  sleep 1
  echo "exit"
) | bluetoothctl > /dev/null 2>&1

echo "[4/4] Creando puerto serie virtual /dev/rfcomm0..."
sudo rfcomm release /dev/rfcomm0 2>/dev/null
sudo rfcomm bind /dev/rfcomm0 "$TARGET_MAC" 1
sudo chmod 666 /dev/rfcomm0

if [ -e /dev/rfcomm0 ]; then
    echo ""
    echo "==================================================================="
    echo " [EXITO] Puerto /dev/rfcomm0 vinculado a $TARGET_MAC"
    echo " Iniciando aplicacion SFML..."
    echo "==================================================================="
    ./ArduinoController /dev/rfcomm0
else
    echo "[!] Intentando conexion directa..."
    ./ArduinoController /dev/rfcomm0
fi
