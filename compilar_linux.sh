#!/bin/bash
echo "==================================================================="
echo "  COMPILANDO APLICACION SFML - CONTROL ARDUINO BLUETOOTH (LINUX)  "
echo "==================================================================="

g++ -std=c++17 -O2 main.cpp SerialPort.cpp -o ArduinoController -lsfml-graphics -lsfml-window -lsfml-system

if [ $? -eq 0 ]; then
    echo ""
    echo "[EXITO] Compilacion completada satisfactoriamente."
    echo "Iniciando aplicacion..."
    ./ArduinoController
else
    echo ""
    echo "[ERROR] Fallo la compilacion. Asegurate de tener libsfml-dev instalado."
fi
