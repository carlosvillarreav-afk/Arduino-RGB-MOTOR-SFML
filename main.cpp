#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include "SerialPort.hpp"
#include "UIElements.hpp"

using namespace std;
using namespace sf;

// Enumeración para el control de vistas
enum class ActiveView {
    RGB_CONTROL,
    MOTOR_CONTROL
};

/**
 * @brief Intenta cargar una fuente tipográfica desde múltiples rutas estándar de Windows y Linux.
 */
bool loadSystemFont(Font& font) {
    vector<string> fontPaths = {
        "arial.ttf",
        "font.ttf",
        "./arial.ttf",
        "./font.ttf",
        "/usr/share/fonts/google-droid-sans-fonts/DroidSans.ttf",
        "/usr/share/fonts/google-droid-sans-fonts/DroidSans-Bold.ttf",
        "/usr/share/fonts/google-carlito-fonts/Carlito-Regular.ttf",
        "/usr/share/fonts/google-noto/NotoSans-Regular.ttf",
        "/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
        "C:\\Windows\\Fonts\\segoeui.ttf",
        "C:\\Windows\\Fonts\\calibri.ttf"
    };

    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            cout << "[SISTEMA] Tipografia cargada exitosamente: " << path << endl;
            return true;
        }
    }
    return false;
}

/**
 * @brief Genera una representación hexadecimal de un color (#RRGGBB).
 */
string colorToHex(Uint8 r, Uint8 g, Uint8 b) {
    stringstream ss;
    ss << "#" << hex << uppercase << setfill('0')
       << setw(2) << (int)r
       << setw(2) << (int)g
       << setw(2) << (int)b;
    return ss.str();
}

int main(int argc, char* argv[]) {
    // Configuración de la ventana principal
    const unsigned int WINDOW_WIDTH = 960;
    const unsigned int WINDOW_HEIGHT = 700;

    ContextSettings settings;
    settings.antialiasingLevel = 8; // Suavizado de bordes

    RenderWindow window(
        VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Controlador Arduino Bluetooth - SFML Modern GUI",
        Style::Titlebar | Style::Close,
        settings
    );
    window.setFramerateLimit(60);

    // Carga de fuente tipográfica
    Font font;
    if (!loadSystemFont(font)) {
        cerr << "[ERROR CRITICO] No se encontro ninguna fuente. Coloca 'arial.ttf' en la carpeta del ejecutable." << endl;
    }

    // Determinación del puerto por defecto según Sistema Operativo o argumento CLI
#if defined(_WIN32) || defined(_WIN64)
    string defaultPort = (argc > 1) ? argv[1] : "COM3";
#else
    string defaultPort = (argc > 1) ? argv[1] : "/dev/rfcomm0";
#endif
    const int DEFAULT_BAUD = 9600;
    SerialPort serial(defaultPort, DEFAULT_BAUD);

    // Estado global de la aplicación
    ActiveView currentView = ActiveView::RGB_CONTROL;
    string lastCommandSent = "RGB:185,70,240";
    Clock sendThrottleClock;
    Clock txLedClock;
    const Time SEND_MIN_INTERVAL = milliseconds(25);

    // -------------------------------------------------------------
    // HEADER Y ENCABEZADO
    // -------------------------------------------------------------
    Card headerCard(20.0f, 15.0f, WINDOW_WIDTH - 40.0f, 70.0f, Color(20, 24, 36), Color(38, 45, 68));

    // Icono decorativo de Bluetooth
    CircleShape btIconBg(16.0f);
    btIconBg.setPosition(38.0f, 34.0f);
    btIconBg.setFillColor(Color(79, 70, 229, 50));
    btIconBg.setOutlineThickness(1.5f);
    btIconBg.setOutlineColor(Color(99, 102, 241));

    Text btSymbol;
    btSymbol.setFont(font);
    btSymbol.setString("BT");
    btSymbol.setCharacterSize(13);
    btSymbol.setStyle(Text::Bold);
    btSymbol.setFillColor(Color(129, 140, 248));
    FloatRect btSymBounds = btSymbol.getLocalBounds();
    btSymbol.setOrigin(btSymBounds.left + btSymBounds.width / 2.0f, btSymBounds.top + btSymBounds.height / 2.0f);
    btSymbol.setPosition(54.0f, 50.0f);

    Text titleText;
    titleText.setFont(font);
    titleText.setString("ARDUINO BLUETOOTH CONTROLLER");
    titleText.setCharacterSize(20);
    titleText.setStyle(Text::Bold);
    titleText.setFillColor(Color(245, 247, 252));
    titleText.setPosition(80.0f, 26.0f);

    Text subTitleText;
    subTitleText.setFont(font);
    subTitleText.setString("Panel de Control de Hardware en Tiempo Real  |  PWM & Serial API");
    subTitleText.setCharacterSize(12);
    subTitleText.setFillColor(Color(140, 150, 175));
    subTitleText.setPosition(80.0f, 52.0f);

    // Badge de estado de conexión
    RectangleShape statusBadge(Vector2f(235.0f, 38.0f));
    statusBadge.setPosition(WINDOW_WIDTH - 275.0f, 31.0f);
    statusBadge.setOutlineThickness(1.5f);

    CircleShape statusLed(6.0f);
    statusLed.setPosition(WINDOW_WIDTH - 260.0f, 44.0f);

    Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(13);
    statusText.setStyle(Text::Bold);
    statusText.setPosition(WINDOW_WIDTH - 240.0f, 41.0f);

    auto updateStatusBadge = [&]() {
        if (serial.isConnected()) {
            statusBadge.setFillColor(Color(16, 185, 129, 25));
            statusBadge.setOutlineColor(Color(16, 185, 129));
            statusLed.setFillColor(Color(16, 185, 129));
            statusText.setString("CONECTADO (" + serial.getPortName() + ")");
            statusText.setFillColor(Color(52, 211, 153));
        } else {
            statusBadge.setFillColor(Color(245, 158, 11, 25));
            statusBadge.setOutlineColor(Color(245, 158, 11));
            statusLed.setFillColor(Color(245, 158, 11));
            statusText.setString("MODO DEMO (SIN BT)");
            statusText.setFillColor(Color(251, 191, 36));
        }
    };
    updateStatusBadge();

    // -------------------------------------------------------------
    // PESTAÑAS DE NAVEGACIÓN
    // -------------------------------------------------------------
    Button tabRGB(20.0f, 100.0f, 250.0f, 46.0f, "1. Control de LED RGB", font, 15);
    Button tabMotor(285.0f, 100.0f, 250.0f, 46.0f, "2. Control de Motor", font, 15);
    tabRGB.setActive(true);

    Button btnReconnect(WINDOW_WIDTH - 170.0f, 100.0f, 150.0f, 46.0f, "Reconectar COM", font, 13);
    btnReconnect.setColors(Color(28, 32, 48), Color(45, 52, 78), Color(79, 70, 229));

    // Tarjeta principal del contenido
    Card mainCard(20.0f, 160.0f, WINDOW_WIDTH - 40.0f, 465.0f, Color(16, 19, 28), Color(32, 38, 56));

    // Título y descripción de sección
    Text sectionTitle;
    sectionTitle.setFont(font);
    sectionTitle.setCharacterSize(20);
    sectionTitle.setStyle(Text::Bold);
    sectionTitle.setFillColor(Color(255, 255, 255));
    sectionTitle.setPosition(45.0f, 180.0f);

    Text sectionDesc;
    sectionDesc.setFont(font);
    sectionDesc.setCharacterSize(13);
    sectionDesc.setFillColor(Color(156, 163, 180));
    sectionDesc.setPosition(45.0f, 210.0f);

    // -------------------------------------------------------------
    // CONTROLES DE VISTA 1: RGB
    // -------------------------------------------------------------
    Slider sliderRed(45.0f, 290.0f, 470.0f, 14.0f, 0, 255, 185, "Canal Rojo (R) - Pin 3", font, Color(239, 68, 68));
    Slider sliderGreen(45.0f, 370.0f, 470.0f, 14.0f, 0, 255, 70, "Canal Verde (G) - Pin 5", font, Color(16, 185, 129));
    Slider sliderBlue(45.0f, 450.0f, 470.0f, 14.0f, 0, 255, 240, "Canal Azul (B) - Pin 6", font, Color(59, 130, 246));

    // Panel de previsualización cromática
    Card colorPreviewCard(555.0f, 260.0f, 360.0f, 340.0f, Color(22, 26, 38), Color(42, 50, 74));

    RectangleShape colorPreviewBox(Vector2f(320.0f, 160.0f));
    colorPreviewBox.setPosition(575.0f, 280.0f);
    colorPreviewBox.setOutlineThickness(2.5f);
    colorPreviewBox.setOutlineColor(Color(60, 70, 100));

    Text previewHeader;
    previewHeader.setFont(font);
    previewHeader.setString("COLOR RESULTANTE (MEZCLA)");
    previewHeader.setCharacterSize(12);
    previewHeader.setStyle(Text::Bold);
    previewHeader.setFillColor(Color(160, 170, 195));
    previewHeader.setPosition(575.0f, 455.0f);

    // Badge para código HEX
    RectangleShape hexBadge(Vector2f(150.0f, 36.0f));
    hexBadge.setPosition(575.0f, 480.0f);
    hexBadge.setFillColor(Color(28, 33, 50));
    hexBadge.setOutlineThickness(1.2f);
    hexBadge.setOutlineColor(Color(79, 70, 229));

    Text hexColorText;
    hexColorText.setFont(font);
    hexColorText.setCharacterSize(16);
    hexColorText.setStyle(Text::Bold);
    hexColorText.setFillColor(Color(255, 255, 255));

    // Badge para código RGB
    RectangleShape rgbBadge(Vector2f(155.0f, 36.0f));
    rgbBadge.setPosition(740.0f, 480.0f);
    rgbBadge.setFillColor(Color(28, 33, 50));
    rgbBadge.setOutlineThickness(1.2f);
    rgbBadge.setOutlineColor(Color(55, 65, 95));

    Text rgbValText;
    rgbValText.setFont(font);
    rgbValText.setCharacterSize(14);
    rgbValText.setStyle(Text::Bold);
    rgbValText.setFillColor(Color(148, 163, 184));

    Text cmdProtocolText;
    cmdProtocolText.setFont(font);
    cmdProtocolText.setCharacterSize(12);
    cmdProtocolText.setFillColor(Color(129, 140, 248));
    cmdProtocolText.setPosition(575.0f, 530.0f);

    // Botones de presets RGB estilizados
    Button btnColorOff(45.0f, 520.0f, 90.0f, 38.0f, "Apagar", font, 12);
    Button btnColorRed(142.0f, 520.0f, 85.0f, 38.0f, "Rojo", font, 12);
    Button btnColorGreen(234.0f, 520.0f, 85.0f, 38.0f, "Verde", font, 12);
    Button btnColorBlue(326.0f, 520.0f, 85.0f, 38.0f, "Azul", font, 12);
    Button btnColorYellow(418.0f, 520.0f, 95.0f, 38.0f, "Amarillo", font, 12);

    Button btnColorCyan(45.0f, 566.0f, 90.0f, 38.0f, "Cyan", font, 12);
    Button btnColorPurple(142.0f, 566.0f, 85.0f, 38.0f, "Violeta", font, 12);
    Button btnColorOrange(234.0f, 566.0f, 85.0f, 38.0f, "Naranja", font, 12);
    Button btnColorWhite(326.0f, 566.0f, 85.0f, 38.0f, "Blanco", font, 12);
    Button btnColorMax(418.0f, 566.0f, 95.0f, 38.0f, "Aleatorio", font, 12);

    btnColorOff.setDotColor(Color(100, 100, 100));
    btnColorRed.setDotColor(Color(239, 68, 68));
    btnColorGreen.setDotColor(Color(16, 185, 129));
    btnColorBlue.setDotColor(Color(59, 130, 246));
    btnColorYellow.setDotColor(Color(234, 179, 8));
    btnColorCyan.setDotColor(Color(6, 182, 212));
    btnColorPurple.setDotColor(Color(168, 85, 247));
    btnColorOrange.setDotColor(Color(249, 115, 22));
    btnColorWhite.setDotColor(Color(255, 255, 255));
    btnColorMax.setDotColor(Color(236, 72, 153));

    // -------------------------------------------------------------
    // CONTROLES DE VISTA 2: MOTOR
    // -------------------------------------------------------------
    Slider sliderMotor(45.0f, 310.0f, 480.0f, 18.0f, 0, 255, 190, "Velocidad del Motor (PWM 0 - 255) - Pin 9", font, Color(6, 182, 212));

    Card motorGaugeCard(565.0f, 250.0f, 350.0f, 350.0f, Color(22, 26, 38), Color(42, 50, 74));

    // Tacómetro circular gráfico
    CircleShape gaugeOuter(90.0f);
    gaugeOuter.setOrigin(90.0f, 90.0f);
    gaugeOuter.setPosition(740.0f, 360.0f);
    gaugeOuter.setFillColor(Color(18, 21, 32));
    gaugeOuter.setOutlineThickness(5.0f);
    gaugeOuter.setOutlineColor(Color(38, 46, 68));

    CircleShape motorHub(36.0f);
    motorHub.setOrigin(36.0f, 36.0f);
    motorHub.setPosition(740.0f, 360.0f);
    motorHub.setFillColor(Color(28, 34, 52));
    motorHub.setOutlineThickness(3.0f);
    motorHub.setOutlineColor(Color(6, 182, 212));

    RectangleShape motorBlade1(Vector2f(110.0f, 8.0f));
    motorBlade1.setOrigin(55.0f, 4.0f);
    motorBlade1.setPosition(740.0f, 360.0f);
    motorBlade1.setFillColor(Color(6, 182, 212, 200));

    RectangleShape motorBlade2(Vector2f(110.0f, 8.0f));
    motorBlade2.setOrigin(55.0f, 4.0f);
    motorBlade2.setPosition(740.0f, 360.0f);
    motorBlade2.setRotation(90.0f);
    motorBlade2.setFillColor(Color(6, 182, 212, 200));

    float motorRotationAngle = 0.0f;

    Text motorPercentBigText;
    motorPercentBigText.setFont(font);
    motorPercentBigText.setCharacterSize(38);
    motorPercentBigText.setStyle(Text::Bold);
    motorPercentBigText.setFillColor(Color(6, 182, 212));

    Text motorPwmDetailText;
    motorPwmDetailText.setFont(font);
    motorPwmDetailText.setCharacterSize(16);
    motorPwmDetailText.setFillColor(Color(180, 190, 210));

    RectangleShape motorStatusBadge(Vector2f(280.0f, 34.0f));
    motorStatusBadge.setPosition(600.0f, 545.0f);
    motorStatusBadge.setOutlineThickness(1.2f);

    Text motorStatusIndicatorText;
    motorStatusIndicatorText.setFont(font);
    motorStatusIndicatorText.setCharacterSize(13);
    motorStatusIndicatorText.setStyle(Text::Bold);

    // Botones de presets para Motor
    Button btnMotorStop(45.0f, 400.0f, 90.0f, 42.0f, "0% (STOP)", font, 13);
    Button btnMotor25(142.0f, 400.0f, 85.0f, 42.0f, "25% ECO", font, 13);
    Button btnMotor50(234.0f, 400.0f, 85.0f, 42.0f, "50% MED", font, 13);
    Button btnMotor75(326.0f, 400.0f, 85.0f, 42.0f, "75% ALTO", font, 13);
    Button btnMotor100(418.0f, 400.0f, 105.0f, 42.0f, "100% MAX", font, 13);

    btnMotorStop.setColors(Color(70, 20, 20), Color(110, 30, 30), Color(239, 68, 68));
    btnMotor100.setColors(Color(15, 65, 80), Color(25, 100, 125), Color(6, 182, 212));

    // -------------------------------------------------------------
    // BARRA INFERIOR DE ESTADO
    // -------------------------------------------------------------
    Card bottomBarCard(20.0f, WINDOW_HEIGHT - 55.0f, WINDOW_WIDTH - 40.0f, 42.0f, Color(20, 24, 36), Color(38, 45, 68));

    CircleShape txLed(4.5f);
    txLed.setPosition(36.0f, WINDOW_HEIGHT - 34.0f);
    txLed.setFillColor(Color(100, 100, 100));

    Text bottomStatusLabel;
    bottomStatusLabel.setFont(font);
    bottomStatusLabel.setCharacterSize(13);
    bottomStatusLabel.setFillColor(Color(160, 170, 195));
    bottomStatusLabel.setPosition(52.0f, WINDOW_HEIGHT - 42.0f);

    Text bottomCmdLabel;
    bottomCmdLabel.setFont(font);
    bottomCmdLabel.setCharacterSize(13);
    bottomCmdLabel.setStyle(Text::Bold);
    bottomCmdLabel.setFillColor(Color(129, 140, 248));
    bottomCmdLabel.setPosition(WINDOW_WIDTH - 380.0f, WINDOW_HEIGHT - 42.0f);

    // -------------------------------------------------------------
    // ENVÍO DE COMANDOS SERIE
    // -------------------------------------------------------------
    auto sendRGBCommand = [&](int r, int g, int b, bool force = false) {
        if (!force && sendThrottleClock.getElapsedTime() < SEND_MIN_INTERVAL) {
            return;
        }
        sendThrottleClock.restart();
        txLedClock.restart();

        stringstream ss;
        ss << "RGB:" << r << "," << g << "," << b << "\n";
        string cmd = ss.str();
        serial.writeData(cmd);
        lastCommandSent = cmd.substr(0, cmd.length() - 1);
    };

    auto sendMotorCommand = [&](int val, bool force = false) {
        if (!force && sendThrottleClock.getElapsedTime() < SEND_MIN_INTERVAL) {
            return;
        }
        sendThrottleClock.restart();
        txLedClock.restart();

        stringstream ss;
        ss << "M:" << val << "\n";
        string cmd = ss.str();
        serial.writeData(cmd);
        lastCommandSent = cmd.substr(0, cmd.length() - 1);
    };

    // Envío inicial
    sendRGBCommand(sliderRed.getValue(), sliderGreen.getValue(), sliderBlue.getValue(), true);

    Clock deltaClock;

    // -------------------------------------------------------------
    // BUCLE PRINCIPAL DE SFML
    // -------------------------------------------------------------
    while (window.isOpen()) {
        float dt = deltaClock.restart().asSeconds();
        Event event;

        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }

            // Manejo de Pestañas
            if (tabRGB.handleEvent(event, window)) {
                currentView = ActiveView::RGB_CONTROL;
                tabRGB.setActive(true);
                tabMotor.setActive(false);
            }
            if (tabMotor.handleEvent(event, window)) {
                currentView = ActiveView::MOTOR_CONTROL;
                tabMotor.setActive(true);
                tabRGB.setActive(false);
            }
            if (btnReconnect.handleEvent(event, window)) {
                cout << "[USUARIO] Reintentando conexion a " << defaultPort << "..." << endl;
                serial.connect(defaultPort, DEFAULT_BAUD);
                updateStatusBadge();
            }

            // Manejo de eventos según la vista activa
            if (currentView == ActiveView::RGB_CONTROL) {
                bool rChanged = sliderRed.handleEvent(event, window);
                bool gChanged = sliderGreen.handleEvent(event, window);
                bool bChanged = sliderBlue.handleEvent(event, window);

                if (rChanged || gChanged || bChanged) {
                    sendRGBCommand(sliderRed.getValue(), sliderGreen.getValue(), sliderBlue.getValue());
                }
                if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left) {
                    sendRGBCommand(sliderRed.getValue(), sliderGreen.getValue(), sliderBlue.getValue(), true);
                }

                // Presets RGB
                if (btnColorOff.handleEvent(event, window)) {
                    sliderRed.setValue(0); sliderGreen.setValue(0); sliderBlue.setValue(0);
                    sendRGBCommand(0, 0, 0, true);
                }
                if (btnColorRed.handleEvent(event, window)) {
                    sliderRed.setValue(255); sliderGreen.setValue(0); sliderBlue.setValue(0);
                    sendRGBCommand(255, 0, 0, true);
                }
                if (btnColorGreen.handleEvent(event, window)) {
                    sliderRed.setValue(0); sliderGreen.setValue(255); sliderBlue.setValue(0);
                    sendRGBCommand(0, 255, 0, true);
                }
                if (btnColorBlue.handleEvent(event, window)) {
                    sliderRed.setValue(0); sliderGreen.setValue(0); sliderBlue.setValue(255);
                    sendRGBCommand(0, 0, 255, true);
                }
                if (btnColorYellow.handleEvent(event, window)) {
                    sliderRed.setValue(255); sliderGreen.setValue(220); sliderBlue.setValue(0);
                    sendRGBCommand(255, 220, 0, true);
                }
                if (btnColorCyan.handleEvent(event, window)) {
                    sliderRed.setValue(0); sliderGreen.setValue(255); sliderBlue.setValue(255);
                    sendRGBCommand(0, 255, 255, true);
                }
                if (btnColorPurple.handleEvent(event, window)) {
                    sliderRed.setValue(180); sliderGreen.setValue(50); sliderBlue.setValue(240);
                    sendRGBCommand(180, 50, 240, true);
                }
                if (btnColorOrange.handleEvent(event, window)) {
                    sliderRed.setValue(255); sliderGreen.setValue(120); sliderBlue.setValue(0);
                    sendRGBCommand(255, 120, 0, true);
                }
                if (btnColorWhite.handleEvent(event, window)) {
                    sliderRed.setValue(255); sliderGreen.setValue(255); sliderBlue.setValue(255);
                    sendRGBCommand(255, 255, 255, true);
                }
                if (btnColorMax.handleEvent(event, window)) {
                    int randR = rand() % 256;
                    int randG = rand() % 256;
                    int randB = rand() % 256;
                    sliderRed.setValue(randR); sliderGreen.setValue(randG); sliderBlue.setValue(randB);
                    sendRGBCommand(randR, randG, randB, true);
                }

            } else if (currentView == ActiveView::MOTOR_CONTROL) {
                bool mChanged = sliderMotor.handleEvent(event, window);
                if (mChanged) {
                    sendMotorCommand(sliderMotor.getValue());
                }
                if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left) {
                    sendMotorCommand(sliderMotor.getValue(), true);
                }

                // Presets Motor
                if (btnMotorStop.handleEvent(event, window)) {
                    sliderMotor.setValue(0);
                    sendMotorCommand(0, true);
                }
                if (btnMotor25.handleEvent(event, window)) {
                    sliderMotor.setValue(64);
                    sendMotorCommand(64, true);
                }
                if (btnMotor50.handleEvent(event, window)) {
                    sliderMotor.setValue(128);
                    sendMotorCommand(128, true);
                }
                if (btnMotor75.handleEvent(event, window)) {
                    sliderMotor.setValue(191);
                    sendMotorCommand(191, true);
                }
                if (btnMotor100.handleEvent(event, window)) {
                    sliderMotor.setValue(255);
                    sendMotorCommand(255, true);
                }
            }
        }

        // -------------------------------------------------------------
        // ANIMACIONES Y ESTADOS
        // -------------------------------------------------------------
        int currentRed = sliderRed.getValue();
        int currentGreen = sliderGreen.getValue();
        int currentBlue = sliderBlue.getValue();
        int currentMotorPWM = sliderMotor.getValue();
        float motorPercentage = (currentMotorPWM / 255.0f) * 100.0f;

        // Rotación de motor proporcional al PWM
        if (currentMotorPWM > 0) {
            float speedMultiplier = 90.0f + (currentMotorPWM / 255.0f) * 900.0f;
            motorRotationAngle += speedMultiplier * dt;
            if (motorRotationAngle >= 360.0f) motorRotationAngle -= 360.0f;
            motorBlade1.setRotation(motorRotationAngle);
            motorBlade2.setRotation(motorRotationAngle + 90.0f);
        }

        // Actualizar datos de RGB
        colorPreviewBox.setFillColor(Color(currentRed, currentGreen, currentBlue));
        
        string hexStr = colorToHex(currentRed, currentGreen, currentBlue);
        hexColorText.setString("HEX: " + hexStr);
        FloatRect hexB = hexColorText.getLocalBounds();
        hexColorText.setOrigin(hexB.left + hexB.width / 2.0f, hexB.top + hexB.height / 2.0f);
        hexColorText.setPosition(650.0f, 498.0f);

        stringstream ssRgb;
        ssRgb << "RGB (" << currentRed << ", " << currentGreen << ", " << currentBlue << ")";
        rgbValText.setString(ssRgb.str());
        FloatRect rgbB = rgbValText.getLocalBounds();
        rgbValText.setOrigin(rgbB.left + rgbB.width / 2.0f, rgbB.top + rgbB.height / 2.0f);
        rgbValText.setPosition(817.0f, 498.0f);

        cmdProtocolText.setString("Trama enviada por serie: RGB:" + to_string(currentRed) + "," + to_string(currentGreen) + "," + to_string(currentBlue) + "\\n");

        // Actualizar datos de Motor
        stringstream ssPercent, ssPwm;
        ssPercent << fixed << setprecision(1) << motorPercentage << "%";
        motorPercentBigText.setString(ssPercent.str());
        FloatRect pBounds = motorPercentBigText.getLocalBounds();
        motorPercentBigText.setOrigin(pBounds.left + pBounds.width / 2.0f, pBounds.top + pBounds.height / 2.0f);
        motorPercentBigText.setPosition(740.0f, 475.0f);

        ssPwm << "Potencia PWM: " << currentMotorPWM << " / 255";
        motorPwmDetailText.setString(ssPwm.str());
        FloatRect pwmBounds = motorPwmDetailText.getLocalBounds();
        motorPwmDetailText.setOrigin(pwmBounds.left + pwmBounds.width / 2.0f, pwmBounds.top + pwmBounds.height / 2.0f);
        motorPwmDetailText.setPosition(740.0f, 515.0f);

        if (currentMotorPWM == 0) {
            motorStatusIndicatorText.setString("ESTADO: MOTOR DETENIDO (0%)");
            motorStatusIndicatorText.setFillColor(Color(239, 68, 68));
            motorStatusBadge.setFillColor(Color(239, 68, 68, 25));
            motorStatusBadge.setOutlineColor(Color(239, 68, 68));
            gaugeOuter.setOutlineColor(Color(45, 52, 74));
        } else if (currentMotorPWM < 90) {
            motorStatusIndicatorText.setString("ESTADO: VELOCIDAD BAJA (ECO)");
            motorStatusIndicatorText.setFillColor(Color(251, 191, 36));
            motorStatusBadge.setFillColor(Color(251, 191, 36, 25));
            motorStatusBadge.setOutlineColor(Color(251, 191, 36));
            gaugeOuter.setOutlineColor(Color(251, 191, 36));
        } else if (currentMotorPWM < 190) {
            motorStatusIndicatorText.setString("ESTADO: REGIMEN MEDIO ACTIVO");
            motorStatusIndicatorText.setFillColor(Color(52, 211, 153));
            motorStatusBadge.setFillColor(Color(52, 211, 153, 25));
            motorStatusBadge.setOutlineColor(Color(52, 211, 153));
            gaugeOuter.setOutlineColor(Color(52, 211, 153));
        } else {
            motorStatusIndicatorText.setString("ESTADO: POTENCIA MAXIMA (TURBO)");
            motorStatusIndicatorText.setFillColor(Color(6, 182, 212));
            motorStatusBadge.setFillColor(Color(6, 182, 212, 25));
            motorStatusBadge.setOutlineColor(Color(6, 182, 212));
            gaugeOuter.setOutlineColor(Color(6, 182, 212));
        }
        FloatRect stB = motorStatusIndicatorText.getLocalBounds();
        motorStatusIndicatorText.setOrigin(stB.left + stB.width / 2.0f, stB.top + stB.height / 2.0f);
        motorStatusIndicatorText.setPosition(740.0f, 562.0f);

        // Indicador LED TX (parpadeo al enviar comandos)
        if (txLedClock.getElapsedTime() < milliseconds(80)) {
            txLed.setFillColor(Color(52, 211, 153)); // Verde activo
        } else {
            txLed.setFillColor(Color(70, 80, 105));  // Inactivo
        }

        // Actualizar barra inferior
        bottomStatusLabel.setString("Puerto: " + serial.getPortName() + " @ " + to_string(serial.getBaudRate()) + " bps  |  " + (serial.isConnected() ? "Hardware Vinculado" : "Modo Simulacion Activo"));
        bottomCmdLabel.setString("Ultimo comando TX: " + lastCommandSent);

        // -------------------------------------------------------------
        // RENDERIZADO
        // -------------------------------------------------------------
        window.clear(Color(12, 14, 22)); // Fondo moderno ultra oscuro

        // Dibujar Header
        headerCard.draw(window);
        window.draw(btIconBg);
        window.draw(btSymbol);
        window.draw(titleText);
        window.draw(subTitleText);
        window.draw(statusBadge);
        window.draw(statusLed);
        window.draw(statusText);

        // Navegación
        tabRGB.draw(window);
        tabMotor.draw(window);
        btnReconnect.draw(window);

        // Tarjeta Principal
        mainCard.draw(window);

        if (currentView == ActiveView::RGB_CONTROL) {
            sectionTitle.setString("Control de Iluminacion LED RGB");
            sectionDesc.setString("Permite graduar la intensidad de los colores Rojo, Verde y Azul mediante modulacion de ancho de pulso (PWM)\npara crear cualquier combinacion cromatica.");
            window.draw(sectionTitle);
            window.draw(sectionDesc);

            // Sliders
            sliderRed.draw(window);
            sliderGreen.draw(window);
            sliderBlue.draw(window);

            // Previsualización
            colorPreviewCard.draw(window);
            window.draw(colorPreviewBox);
            window.draw(previewHeader);
            window.draw(hexBadge);
            window.draw(hexColorText);
            window.draw(rgbBadge);
            window.draw(rgbValText);
            window.draw(cmdProtocolText);

            // Botones de presets
            btnColorOff.draw(window);
            btnColorRed.draw(window);
            btnColorGreen.draw(window);
            btnColorBlue.draw(window);
            btnColorYellow.draw(window);
            btnColorCyan.draw(window);
            btnColorPurple.draw(window);
            btnColorOrange.draw(window);
            btnColorWhite.draw(window);
            btnColorMax.draw(window);

        } else if (currentView == ActiveView::MOTOR_CONTROL) {
            sectionTitle.setString("Control de Velocidad de Motor DC");
            sectionDesc.setString("Permite regular la velocidad de giro de un motor DC mediante una salida PWM de 0 a 100% de su capacidad.");
            window.draw(sectionTitle);
            window.draw(sectionDesc);

            // Slider Motor
            sliderMotor.draw(window);

            // Indicador Tacómetro
            motorGaugeCard.draw(window);
            window.draw(gaugeOuter);
            window.draw(motorBlade1);
            window.draw(motorBlade2);
            window.draw(motorHub);
            window.draw(motorPercentBigText);
            window.draw(motorPwmDetailText);
            window.draw(motorStatusBadge);
            window.draw(motorStatusIndicatorText);

            // Presets Motor
            btnMotorStop.draw(window);
            btnMotor25.draw(window);
            btnMotor50.draw(window);
            btnMotor75.draw(window);
            btnMotor100.draw(window);
        }

        // Barra Inferior
        bottomBarCard.draw(window);
        window.draw(txLed);
        window.draw(bottomStatusLabel);
        window.draw(bottomCmdLabel);

        window.display();
    }

    return 0;
}
