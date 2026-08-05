# 📱 Arduino Bluetooth Controller - App Móvil Android (Flutter)

Aplicación móvil profesional desarrollada en **Flutter / Dart** para controlar iluminación LED RGB y velocidad de Motor DC en Arduino mediante Bluetooth clásico (**HC-05 / HC-06 / BT04-A**).

---

## ✨ Características Principales

* 🎨 **Diseño Dark Mode Premium (Cyberpunk/Glassmorphism)**:
  * Paleta oscura con contrastes de neón (#00E5FF, #00E676, #FF3366, #9D4EDD).
  * Renderizado fluido a 60/120 FPS.
* 💡 **Control de LED RGB**:
  * Sliders táctiles independientes para los canales Rojo, Verde y Azul con halos de brillo.
  * Caja de previsualización con código HEX y valores RGB en vivo.
  * Paleta de 10 presets rápidos (*Apagar, Rojo, Verde, Azul, Amarillo, Cyan, Violeta, Naranja, Blanco, Aleatorio*).
  * Envío serie con formato: `RGB:R,G,B\n`
* ⚙️ **Control de Motor DC con Tacómetro Dinámico**:
  * Tacómetro radial con animación de turbina/hélice cuya velocidad de giro es proporcional al PWM.
  * Slider de modulación PWM (0 - 255) y visualización de porcentaje (0% - 100%).
  * Botones de aceleración rápida: *Stop, Eco (25%), Medio (50%), Potencia (75%), Turbo (100%)*.
  * Envío serie con formato: `M:VALOR\n`
* 📶 **Gestión Bluetooth SPP & Modo Demostración**:
  * Escaneo y selección de dispositivos emparejados.
  * Reconexión automática con tu módulo `BT04-A` (MAC `98:DA:20:09:A6:D6`).
  * Modo de simulación/prueba integrado si no hay conexión física.

---

## 🛠️ Cómo Compilar y Generar el Archivo `.apk`

### Método A: Compilar Localmente en tu Computadora con Flutter SDK

1. **Instalar dependencias**:
   ```bash
   cd arduino_control_flutter
   flutter pub get
   ```

2. **Generar el instalador APK**:
   ```bash
   flutter build apk --release
   ```
   > 📌 El archivo generado se encontrará en:  
   > `arduino_control_flutter/build/app/outputs/flutter-apk/app-release.apk`

3. **Instalar en tu teléfono**:
   * Conecta tu celular por USB y ejecuta:
     ```bash
     flutter install
     ```
   * O copia el archivo `app-release.apk` a tu teléfono (vía Google Drive, WhatsApp o cable USB) y pulsa sobre él para instalarlo.

---

### Método B: Ejecutar directamente en Modo Desarrollador (Live Debug)

Conecta tu teléfono Android con la *Depuración USB* activada y ejecuta:
```bash
flutter run
```

---

### Método C: Compilar en la Nube (Sin instalar Flutter en la PC)

Si no tienes el SDK de Flutter instalado en tu computadora:
1. Sube la carpeta `arduino_control_flutter` a un repositorio de **GitHub**.
2. Agrega un flujo de trabajo de **GitHub Actions** (`.github/workflows/build-apk.yml`) y GitHub compilará el `.apk` gratis en la nube, entregándote el enlace de descarga en la pestaña *Releases / Actions*.

---

## 🔗 Vinculación Bluetooth en Android

1. Enciende tu módulo Arduino con el HC-06 / HC-05 / BT04-A conectado.
2. Ve a los **Ajustes de Bluetooth de tu teléfono Android**.
3. Busca dispositivos y selecciona `BT04-A` o `HC-06`.
4. Ingresa el código PIN: **`1234`** (o `0000`).
5. Abre la aplicación **Arduino Controller**, toca la insignia de Bluetooth en la esquina superior derecha y selecciona tu módulo.
