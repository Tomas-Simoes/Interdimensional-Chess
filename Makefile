CXX = g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lglfw -lGLEW -lGL

TARGET = main
BUILD_DIR = build
SRC = src/main.cpp

# Lista de dependências (Header files + Fonte)
DEPS = $(wildcard src/*)

all: $(BUILD_DIR)/$(TARGET)

$(BUILD_DIR)/$(TARGET): $(DEPS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC) $(LDFLAGS)

run: $(BUILD_DIR)/$(TARGET)
	./$(BUILD_DIR)/$(TARGET)

clean:
	rm -rf $(BUILD_DIR)