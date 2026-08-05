cmake_minimum_required(VERSION 3.16)
project(ArduinoBluetoothSFML VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontrar paquete SFML (Graphics, Window, System)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Fuentes del proyecto
set(SOURCES
    main.cpp
    SerialPort.cpp
    SerialPort.hpp
    UIElements.hpp
)

# Definir ejecutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Vincular librerías SFML
target_link_libraries(${PROJECT_NAME} PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

# En Windows vincular librerías del sistema Win32
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        kernel32
        user32
        gdi32
        winspool
        shell32
        ole32
        oleaut32
        uuid
        comdlg32
        advapi32
    )
endif()

# Mensaje informativo
message(STATUS "Configuracion completada para ${PROJECT_NAME}")
