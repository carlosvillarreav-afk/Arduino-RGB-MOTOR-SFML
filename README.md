# 🚀 Arduino Bluetooth Smart Controller (Desktop C++ / Android Flutter / Web PWA)

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B)](https://isocpp.org/)
[![SFML](https://img.shields.io/badge/SFML-2.5%20%2F%202.6-8CC445?style=for-the-badge&logo=sfml)](https://www.sfml-dev.org/)
[![Flutter](https://img.shields.io/badge/Flutter-Android%20App-02569B?style=for-the-badge&logo=flutter)](https://flutter.dev/)
[![Arduino](https://img.shields.io/badge/Arduino-AVR%20Firmware-00979D?style=for-the-badge&logo=arduino)](https://www.arduino.cc/)
[![Bluetooth](https://img.shields.io/badge/Bluetooth-SPP%20%2F%20RFCOMM-0082FC?style=for-the-badge&logo=bluetooth)](https://www.bluetooth.com/)
[![Platforms](https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux%20%7C%20Android%20%7C%20Web-brightgreen?style=for-the-badge)](https://github.com/)

Sistema integral multiplataforma para el control inalámbrico por **Bluetooth (HC-05 / HC-06 / BT04-A)** de **Iluminación LED RGB** y **Velocidad de Motor DC con Modulación PWM** sobre microcontroladores Arduino.

Incluye 3 clientes completos con interfaces gráficas en **Modo Oscuro (Cyberpunk / Glassmorphism)**:
1. 🖥️ **Aplicación de Escritorio Nativa (C++ / SFML)**: Para Windows y Linux.
2. 📱 **Aplicación Móvil Nativa (Flutter / Dart)**: Para smartphones Android con generación de instalador `.apk`.
3. 🌐 **Aplicación Web Progresiva (PWA / Web Bluetooth)**: Para control inmediato desde Google Chrome en cualquier teléfono o PC sin instalar dependencias.

---

## 📂 Estructura del Repositorio

```text
├── ArduinoControl/              # Firmware oficial para Arduino (.ino)
│   └── ArduinoControl.ino       # Firmware receptor y decodificador de comandos serie
│
├── arduino_control_flutter/     # Aplicación Móvil Nativa para Android
│   ├── android/                 # Configuración de permisos Bluetooth para Android 11 a 14+
│   ├── lib/                     # Código fuente Dart (UI, Tacómetro animado y Bluetooth SPP)
│   ├── pubspec.yaml             # Dependencias de Flutter
│   └── README.md                # Guía de compilación a APK
│
├── arduino_web_app/             # Aplicación Web / PWA con Web Bluetooth API
│   └── index.html               # Interfaz móvil táctil responsive para Google Chrome
│
├── main.cpp                     # Aplicación de escritorio C++ / SFML
├── SerialPort.hpp               # Driver serie multiplataforma (Win32 API + POSIX Linux)
├── SerialPort.cpp               # Implementación de conexión serie y reconexión automática
├── UIElements.hpp               # Librería de componentes visuales (Sliders, Botones, Animaciones)
├── arial.ttf                    # Tipografía para la interfaz gráfica SFML
│
├── compilar_linux.sh            # Script de compilación rápida para Linux
├── compilar_windows.bat         # Script de compilación rápida para Windows (MinGW)
├── conectar_bluetooth.sh        # Asistente automático de escaneo y enlace Bluetooth en Linux
├── iniciar_app_movil.sh         # Servidor local para abrir la Web App en el celular
├── CMakeLists.txt               # Configuración para compilación profesional con CMake
├── Makefile                     # Compilación mediante Make
├── .gitignore                   # Exclusión de archivos binarios y temporales
└── README.md                    # Documentación principal del proyecto
```

---

## 🔌 Diagrama de Conexiones de Hardware (Arduino)

### 1. Módulo Bluetooth (HC-05 / HC-06 / BT04-A)
| Pin Bluetooth | Pin Arduino | Nota |
|:---|:---|:---|
| **VCC** | **5V** | Alimentación |
| **GND** | **GND** | Tierra común |
| **TXD** | **Pin 10 (RX)** | Arduino recibe datos del Bluetooth |
| **RXD** | **Pin 11 (TX)** | Arduino transmite datos al Bluetooth (Divisor resistivo 1kΩ/2kΩ recomendado) |

### 2. LED RGB (Cátodo Común o Ánodo Común)
| Canal | Pin Arduino (PWM) | Resistencia |
|:---|:---|:---|
| **Rojo (R)** | **Pin 3 (PWM)** | 220 Ω |
| **Verde (G)** | **Pin 5 (PWM)** | 220 Ω |
| **Azul (B)** | **Pin 6 (PWM)** | 220 Ω |
| **Cátodo (-)** | **GND** | En cátodo común (o a 5V si es ánodo común) |

### 3. Motor DC con Transistor / Driver (PWM)
| Componente | Pin Arduino | Descripción |
|:---|:---|:---|
| **Base / Gate** | **Pin 9 (PWM)** | A través de resistencia de 1kΩ a la base del transistor TIP120 / MOSFET |
| **Colector / Drain** | **Terminal (-) Motor** | Con diodo 1N4007 flyback en paralelo al motor |
| **Emisor / Source** | **GND** | Tierra compartida |

---

## 📡 Protocolo de Comunicación Serie

La comunicación utiliza tramas ASCII a **9600 baudios** terminadas en salto de línea (`\n`):

* **Comando LED RGB**:
  ```text
  RGB:R,G,B\n
  Ejemplo: RGB:185,70,240\n   -> Enciende el LED con color Violeta
  ```
* **Comando de Motor DC**:
  ```text
  M:VALOR\n
  Ejemplo: M:190\n           -> Configura el motor al 74.5% de potencia (PWM 190)
  ```

---

## 💻 Instrucciones de Compilación y Ejecución

### 1. Aplicación de Escritorio en Linux (Fedora / Ubuntu / Debian)
Requiere `SFML` instalado (`sudo dnf install -y SFML-devel` o `sudo apt-get install -y libsfml-dev`):
```bash
./compilar_linux.sh
./conectar_bluetooth.sh
```

### 2. Aplicación de Escritorio en Windows
Compila con MinGW / g++ ejecutando:
```cmd
compilar_windows.bat
```

### 3. Aplicación Móvil Android (Flutter)
```bash
cd arduino_control_flutter
flutter pub get
flutter build apk --release
```
El archivo instalable quedará en `build/app/outputs/flutter-apk/app-release.apk`.

### 4. Aplicación Web / PWA (Para celular sin instalar nada)
```bash
./iniciar_app_movil.sh
```
Abre la dirección IP que aparece en pantalla en **Google Chrome** desde tu teléfono.

---

## 📄 Licencia
Este proyecto se distribuye bajo la licencia **MIT**. Siéntete libre de modificarlo, compartirlo y adaptarlo a tus propios proyectos de robótica y domótica.
