# ====================================================================
# MAKEFILE PARA COMPILACIÓN EN WINDOWS (MinGW / MSYS2 / GCC) Y LINUX
# ====================================================================

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Detección de Sistema Operativo
ifeq ($(OS),Windows_NT)
    TARGET = ArduinoController.exe
    # En Windows con SFML instalado en MinGW o carpetas del proyecto
    LIBS = -lsfml-graphics -lsfml-window -lsfml-system
else
    TARGET = ArduinoController
    LIBS = -lsfml-graphics -lsfml-window -lsfml-system
endif

SRCS = main.cpp SerialPort.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)
	@echo ===================================================
	@echo Compilacion exitosa. Ejecutable generado: $(TARGET)
	@echo ===================================================

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
