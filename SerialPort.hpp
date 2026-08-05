#ifndef SERIAL_PORT_HPP
#define SERIAL_PORT_HPP

#include <string>
#include <iostream>

#if defined(_WIN32) || defined(_WIN64)
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    typedef HANDLE SerialHandle;
#else
    #include <fcntl.h>
    #include <termios.h>
    #include <unistd.h>
    #include <errno.h>
    typedef int SerialHandle;
    #define INVALID_HANDLE_VALUE (-1)
#endif

/**
 * @brief Clase para la gestión de comunicación serie multiplataforma (Windows Win32 API y Linux POSIX).
 * Soporta conexión Bluetooth virtualizada (puertos COM en Windows y /dev/rfcomm* en Linux)
 * y modo simulación/demo en caso de no detectar hardware conectado.
 */
class SerialPort {
private:
    SerialHandle handler;
    bool connected;
    std::string portName;
    int baudRate;

public:
    SerialPort(const std::string& portName = "", int baudRate = 9600);
    ~SerialPort();

    bool connect(const std::string& portName, int baudRate = 9600);
    void disconnect();
    bool isConnected() const;
    bool writeData(const std::string& data);
    
    std::string getPortName() const { return portName; }
    int getBaudRate() const { return baudRate; }
};

#endif // SERIAL_PORT_HPP
