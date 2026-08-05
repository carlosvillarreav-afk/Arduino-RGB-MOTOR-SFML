#include "SerialPort.hpp"
#include <cstring>
#include <thread>
#include <chrono>

using namespace std;

SerialPort::SerialPort(const string& portName, int baudRate) 
    : handler(INVALID_HANDLE_VALUE), connected(false), portName(portName), baudRate(baudRate) {
    if (!portName.empty()) {
        connect(portName, baudRate);
    }
}

SerialPort::~SerialPort() {
    disconnect();
}

bool SerialPort::connect(const string& portName, int baudRate) {
    this->portName = portName;
    this->baudRate = baudRate;
    disconnect();

#if defined(_WIN32) || defined(_WIN64)
    string fullPortName = "\\\\.\\" + portName;

    this->handler = CreateFileA(
        fullPortName.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (this->handler == INVALID_HANDLE_VALUE) {
        cerr << "[AVISO SERIE] No se pudo abrir el puerto " << portName 
             << ". La aplicacion funcionara en [MODO DEMOSTRACION/PRUEBA]." << endl;
        this->connected = false;
        return false;
    }

    DCB dcbSerialParameters = { 0 };
    dcbSerialParameters.DCBlength = sizeof(dcbSerialParameters);

    if (!GetCommState(this->handler, &dcbSerialParameters)) {
        cerr << "[ERROR SERIE] No se pudieron obtener los parametros del puerto " << portName << endl;
        CloseHandle(this->handler);
        this->handler = INVALID_HANDLE_VALUE;
        this->connected = false;
        return false;
    }

    switch (baudRate) {
        case 9600:   dcbSerialParameters.BaudRate = CBR_9600; break;
        case 19200:  dcbSerialParameters.BaudRate = CBR_19200; break;
        case 38400:  dcbSerialParameters.BaudRate = CBR_38400; break;
        case 57600:  dcbSerialParameters.BaudRate = CBR_57600; break;
        case 115200: dcbSerialParameters.BaudRate = CBR_115200; break;
        default:     dcbSerialParameters.BaudRate = CBR_9600; break;
    }

    dcbSerialParameters.ByteSize = 8;
    dcbSerialParameters.StopBits = ONESTOPBIT;
    dcbSerialParameters.Parity   = NOPARITY;
    dcbSerialParameters.fDtrControl = DTR_CONTROL_ENABLE;

    if (!SetCommState(this->handler, &dcbSerialParameters)) {
        cerr << "[ERROR SERIE] No se pudo aplicar la configuracion en " << portName << endl;
        CloseHandle(this->handler);
        this->handler = INVALID_HANDLE_VALUE;
        this->connected = false;
        return false;
    }

    COMMTIMEOUTS timeouts = { 0 };
    timeouts.ReadIntervalTimeout         = 50;
    timeouts.ReadTotalTimeoutConstant    = 50;
    timeouts.ReadTotalTimeoutMultiplier  = 10;
    timeouts.WriteTotalTimeoutConstant   = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;

    if (!SetCommTimeouts(this->handler, &timeouts)) {
        cerr << "[ERROR SERIE] No se pudieron establecer los timeouts en " << portName << endl;
        CloseHandle(this->handler);
        this->handler = INVALID_HANDLE_VALUE;
        this->connected = false;
        return false;
    }

    PurgeComm(this->handler, PURGE_RXCLEAR | PURGE_TXCLEAR);

    this->connected = true;
    cout << "[EXITO SERIE] Conectado exitosamente al puerto " << portName 
         << " a " << baudRate << " baudios." << endl;
    return true;

#else
    // Implementación POSIX para Linux (/dev/rfcomm0, /dev/ttyUSB0, /dev/ttyACM0)
    // Usamos O_RDWR | O_NOCTTY para permitir que el kernel complete la negociación RFCOMM
    this->handler = open(portName.c_str(), O_RDWR | O_NOCTTY);
    if (this->handler < 0) {
        cerr << "[AVISO SERIE] No se pudo abrir " << portName 
             << " (" << strerror(errno) << "). Funcionando en [MODO DEMO]." << endl;
        this->handler = INVALID_HANDLE_VALUE;
        this->connected = false;
        return false;
    }

    // Modo bloqueante para operaciones serie
    fcntl(this->handler, F_SETFL, 0);

    struct termios tty;
    if (tcgetattr(this->handler, &tty) != 0) {
        cerr << "[AVISO SERIE] tcgetattr fallo en " << portName << " (" << strerror(errno) << ")" << endl;
    } else {
        speed_t speed = B9600;
        switch (baudRate) {
            case 9600:   speed = B9600; break;
            case 19200:  speed = B19200; break;
            case 38400:  speed = B38400; break;
            case 57600:  speed = B57600; break;
            case 115200: speed = B115200; break;
            default:     speed = B9600; break;
        }
        cfsetospeed(&tty, speed);
        cfsetispeed(&tty, speed);

        tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8; // 8 bits
        tty.c_iflag &= ~IGNBRK;
        tty.c_lflag = 0; // Modo raw
        tty.c_oflag = 0;
        tty.c_cc[VMIN]  = 0;
        tty.c_cc[VTIME] = 5; // 0.5s timeout

        tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Sin control de flujo por software
        tty.c_cflag |= (CLOCAL | CREAD);
        tty.c_cflag &= ~(PARENB | PARODD);      // Sin paridad
        tty.c_cflag &= ~CSTOPB;                 // 1 bit de parada
        tty.c_cflag &= ~CRTSCTS;                // Sin control por hardware

        tcsetattr(this->handler, TCSANOW, &tty);
    }

    // Pequeña pausa para estabilización de enlace Bluetooth SPP
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    this->connected = true;
    cout << "[EXITO SERIE] Conectado exitosamente a " << portName 
         << " a " << baudRate << " baudios." << endl;
    return true;
#endif
}

void SerialPort::disconnect() {
#if defined(_WIN32) || defined(_WIN64)
    if (this->connected && this->handler != INVALID_HANDLE_VALUE) {
        CloseHandle(this->handler);
        this->handler = INVALID_HANDLE_VALUE;
    }
#else
    if (this->connected && this->handler != INVALID_HANDLE_VALUE) {
        close(this->handler);
        this->handler = INVALID_HANDLE_VALUE;
    }
#endif
    this->connected = false;
}

bool SerialPort::isConnected() const {
    return this->connected;
}

bool SerialPort::writeData(const string& data) {
    if (!this->connected) {
        cout << "[MODO DEMO -> ENVIO SERIE SIMULADO]: " << data;
        return true;
    }

#if defined(_WIN32) || defined(_WIN64)
    DWORD bytesSend = 0;
    bool status = WriteFile(
        this->handler,
        data.c_str(),
        static_cast<DWORD>(data.length()),
        &bytesSend,
        NULL
    );
    if (!status) {
        cerr << "[ERROR SERIE] Fallo al escribir datos en " << this->portName << endl;
        return false;
    }
    return true;
#else
    // En Linux, intentar escribir con reintento si el canal RFCOMM está ocupado
    int retries = 3;
    while (retries > 0) {
        ssize_t bytesWritten = write(this->handler, data.c_str(), data.length());
        if (bytesWritten > 0) {
            return true;
        }
        
        if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EIO) {
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
            retries--;
        } else {
            break;
        }
    }
    
    cerr << "[ERROR SERIE] Fallo al escribir en " << this->portName 
         << " (" << strerror(errno) << ")" << endl;
    return false;
#endif
}
