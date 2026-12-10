CXX = g++
CXXFLAGS = -std=c++17 -Iinclude

SRC = src/main.cpp src/estudiante.cpp src/asignatura.cpp src/sistemaMatriculas.cpp

TARGET = sistema_matriculas

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean