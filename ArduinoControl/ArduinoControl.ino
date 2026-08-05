/*
 =====================================================================================
  PROYECTO: CONTROL DE ILUMINACIÓN RGB Y MOTOR DC POR BLUETOOTH (SFML + ARDUINO)
  AUTOR: Desarrollador Senior C++ / Sistemas Embebidos
  DESCRIPCIÓN:
    Este firmware recibe comandos serie enviados desde la aplicación de escritorio SFML
    mediante un módulo Bluetooth (HC-05 / HM-10) usando SoftwareSerial.
    
    Formatos de comando soportados:
      1) "RGB:R,G,B\n" -> Ejemplo: "RGB:185,70,240\n"
      2) "M:VALOR\n"   -> Ejemplo: "M:190\n"
 =====================================================================================
*/

#include <SoftwareSerial.h>

// =====================================================================================
// DEFINICIÓN DE PINES (ARDUINO UNO / NANO / MEGA)
// =====================================================================================

// Pines de comunicación serie con el módulo Bluetooth (HC-05 / HM-10)
// Pin 10 (Arduino RX) -> Conectar al pin TXD del módulo Bluetooth
// Pin 11 (Arduino TX) -> Conectar al pin RXD del módulo Bluetooth (usar divisor resistivo a 3.3V recomendado)
const uint8_t BT_RX_PIN = 10;
const uint8_t BT_TX_PIN = 11;

// Pines PWM para el control del LED RGB (Deben ser pines con capacidad PWM: ~, como 3, 5, 6, 9)
const uint8_t PIN_LED_RED   = 3; // Pin PWM canal Rojo
const uint8_t PIN_LED_GREEN = 5; // Pin PWM canal Verde
const uint8_t PIN_LED_BLUE  = 6; // Pin PWM canal Azul

// Pin PWM para el control del Motor DC (conectado a la base/gate del transistor o driver L298N/L293D/MOSFET)
const uint8_t PIN_MOTOR_PWM = 9; // Pin PWM control de velocidad del motor

// =====================================================================================
// CONFIGURACIÓN DEL HARDWARE
// =====================================================================================
// Cambia a 'true' si tu LED RGB es de Ánodo Común (0 = Encendido Máximo, 255 = Apagado)
// Mantén en 'false' si es de Cátodo Común (255 = Encendido Máximo, 0 = Apagado)
const bool IS_COMMON_ANODE = false;

// Instancia de SoftwareSerial para el módulo Bluetooth
SoftwareSerial btSerial(BT_RX_PIN, BT_TX_PIN);

// Buffer para la recepción de comandos por serie
String inputBuffer = "";
const size_t MAX_BUFFER_SIZE = 64;

// Variables de estado actual
int currentRed   = 0;
int currentGreen = 0;
int currentBlue  = 0;
int currentMotor = 0;

// =====================================================================================
// FUNCIONES DE CONTROL DE HARDWARE
// =====================================================================================

/**
 * @brief Aplica los valores PWM a los 3 canales del LED RGB.
 * @param r Valor Rojo (0 - 255)
 * @param g Valor Verde (0 - 255)
 * @param b Valor Azul (0 - 255)
 */
void setRGB(int r, int g, int b) {
  // Asegurar límites seguros 0 - 255
  r = constrain(r, 0, 255);
  g = constrain(g, 0, 255);
  b = constrain(b, 0, 255);

  currentRed = r;
  currentGreen = g;
  currentBlue = b;

  if (IS_COMMON_ANODE) {
    analogWrite(PIN_LED_RED,   255 - r);
    analogWrite(PIN_LED_GREEN, 255 - g);
    analogWrite(PIN_LED_BLUE,  255 - b);
  } else {
    analogWrite(PIN_LED_RED,   r);
    analogWrite(PIN_LED_GREEN, g);
    analogWrite(PIN_LED_BLUE,  b);
  }

  Serial.print(F("[RGB APLICADO] -> R: "));
  Serial.print(r);
  Serial.print(F(" | G: "));
  Serial.print(g);
  Serial.print(F(" | B: "));
  Serial.println(b);
}

/**
 * @brief Aplica la velocidad PWM al motor DC.
 * @param speed Velocidad (0 - 255)
 */
void setMotorSpeed(int speed) {
  speed = constrain(speed, 0, 255);
  currentMotor = speed;
  analogWrite(PIN_MOTOR_PWM, speed);

  float percentage = (speed / 255.0) * 100.0;
  Serial.print(F("[MOTOR APLICADO] -> PWM: "));
  Serial.print(speed);
  Serial.print(F(" ("));
  Serial.print(percentage, 1);
  Serial.println(F("%)"));
}

/**
 * @brief Procesa e interpreta la cadena de comando recibida.
 * @param command Cadena con el comando limpio sin '\r' ni '\n'
 */
void processCommand(String command) {
  command.trim(); // Eliminar espacios o saltos de línea residuales

  if (command.length() == 0) return;

  Serial.print(F("[COMANDO RECIBIDO]: "));
  Serial.println(command);

  // Notificaciones internas de estado del módulo Bluetooth (ej: +CONNECTED, +PAIRABLE, +READY, etc.)
  if (command.startsWith("+")) {
    Serial.print(F("[ESTADO BLUETOOTH MODULO]: "));
    Serial.println(command);
    return;
  }

  // 1. Comando de LED RGB: "RGB:R,G,B"
  if (command.startsWith("RGB:")) {
    String data = command.substring(4); // Extraer "R,G,B"
    
    int firstComma = data.indexOf(',');
    int secondComma = data.indexOf(',', firstComma + 1);

    if (firstComma > 0 && secondComma > firstComma) {
      int r = data.substring(0, firstComma).toInt();
      int g = data.substring(firstComma + 1, secondComma).toInt();
      int b = data.substring(secondComma + 1).toInt();

      setRGB(r, g, b);
      btSerial.println(F("OK:RGB"));
    } else {
      Serial.println(F("[ERROR] Formato invalido en comando RGB. Esperado: RGB:R,G,B"));
      btSerial.println(F("ERR:FORMAT_RGB"));
    }
  }
  // 2. Comando de Motor: "M:VALOR"
  else if (command.startsWith("M:")) {
    String data = command.substring(2); // Extraer "VALOR"
    int speed = data.toInt();

    setMotorSpeed(speed);
    btSerial.println(F("OK:MOTOR"));
  }
  else {
    Serial.print(F("[ERROR] Comando desconocido: "));
    Serial.println(command);
    btSerial.println(F("ERR:UNKNOWN_CMD"));
  }
}

// =====================================================================================
// SETUP INICIAL
// =====================================================================================
void setup() {
  // Inicialización de pines como salidas PWM
  pinMode(PIN_LED_RED,   OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_BLUE,  OUTPUT);
  pinMode(PIN_MOTOR_PWM, OUTPUT);

  // Apagar salidas al inicio
  setRGB(0, 0, 0);
  setMotorSpeed(0);

  // Puerto serie principal (USB / Monitor Serie para depuración)
  Serial.begin(9600);
  while (!Serial && millis() < 1000); // Espera breve para conexión USB

  Serial.println(F("=================================================="));
  Serial.println(F(" ARDUINO BLUETOOTH RECEIVER INICIALIZADO          "));
  Serial.println(F(" Pines: RGB(3, 5, 6) | Motor PWM(9) | BT(10, 11) "));
  Serial.println(F("=================================================="));

  // Puerto serie Bluetooth
  btSerial.begin(9600);
  Serial.println(F("Listo para recibir comandos desde la app SFML..."));
}

// =====================================================================================
// BUCLE PRINCIPAL (LOOP)
// =====================================================================================
void loop() {
  // Lectura de datos provenientes del módulo Bluetooth
  while (btSerial.available() > 0) {
    char inChar = (char)btSerial.read();

    if (inChar == '\n' || inChar == '\r') {
      if (inputBuffer.length() > 0) {
        processCommand(inputBuffer);
        inputBuffer = "";
      }
    } else {
      if (inputBuffer.length() < MAX_BUFFER_SIZE) {
        inputBuffer += inChar;
      }
    }
  }

  // Opcional: También permitir enviar comandos desde el Monitor Serie USB para pruebas
  while (Serial.available() > 0) {
    char inChar = (char)Serial.read();

    if (inChar == '\n' || inChar == '\r') {
      if (inputBuffer.length() > 0) {
        processCommand(inputBuffer);
        inputBuffer = "";
      }
    } else {
      if (inputBuffer.length() < MAX_BUFFER_SIZE) {
        inputBuffer += inChar;
      }
    }
  }
}
