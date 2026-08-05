@echo off
title Compilador de Aplicacion SFML + Arduino Bluetooth
color 0A
echo ===================================================================
echo   COMPILANDO APLICACION SFML - CONTROL ARDUINO BLUETOOTH
echo ===================================================================

:: Comprobar si existe g++
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] No se encontro g++ en el PATH de Windows.
    echo Asegurate de tener instalado MinGW-w64 o MSYS2.
    pause
    exit /b
)

:: Comando de compilacion con MinGW y SFML
echo Compilando main.cpp y SerialPort.cpp...
g++ -std=c++17 -O2 main.cpp SerialPort.cpp -o ArduinoController.exe -lsfml-graphics -lsfml-window -lsfml-system

if %errorlevel% equ 0 (
    echo.
    echo [EXITO] Compilacion completada satisfactoriamente.
    echo Se ha generado el archivo: ArduinoController.exe
    echo.
    echo Iniciando aplicacion...
    start ArduinoController.exe
) else (
    echo.
    echo [ERROR] Fallo la compilacion. Revisa que las librerias SFML
    echo (include y lib) esten correctamente configuradas.
    pause
)
