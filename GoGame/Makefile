# Makefile for Go Game Project

# Compiler
CXX = clang++
CXXFLAGS = -std=c++17 -stdlib=libc++ -Wall -Wextra -O2

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = .

# SFML paths (adjust for your system)
SFML_INCLUDE = /opt/homebrew/Cellar/sfml/3.0.2/include
SFML_LIB = /opt/homebrew/Cellar/sfml/3.0.2/lib

# Include and Library flags
INCLUDES = -I$(INC_DIR) -I$(SFML_INCLUDE)
LDFLAGS = -L$(SFML_LIB)
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
RPATH = -Wl,-rpath,$(SFML_LIB)

# Source files
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/Board.cpp \
          $(SRC_DIR)/AI.cpp \
          $(SRC_DIR)/Game.cpp \
          $(SRC_DIR)/UI.cpp

# Object files
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/Board.o \
          $(BUILD_DIR)/AI.o \
          $(BUILD_DIR)/Game.o \
          $(BUILD_DIR)/UI.o

# Target executable
TARGET = $(BIN_DIR)/gogame

# Default target
all: $(TARGET)

# Create build directory if it doesn't exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET) $(LDFLAGS) $(LIBS) $(RPATH)
	@echo "Build complete! Run with: ./gogame"

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build files
clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
	@echo "Clean complete!"

# Run the game
run: $(TARGET)
	./$(TARGET)

# Install (copy to /usr/local/bin)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/
	@echo "Installed to /usr/local/bin/gogame"

# Uninstall
uninstall:
	rm -f /usr/local/bin/gogame
	@echo "Uninstalled from /usr/local/bin"

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)
	@echo "Debug build complete!"

# Release build
release: CXXFLAGS += -O3
release: clean $(TARGET)
	@echo "Release build complete!"

# Help
help:
	@echo "Go Game Makefile"
	@echo "----------------"
	@echo "Targets:"
	@echo "  make          - Build the game"
	@echo "  make clean    - Remove build files"
	@echo "  make run      - Build and run the game"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make release  - Build optimized release"
	@echo "  make install  - Install to /usr/local/bin"
	@echo "  make uninstall- Remove from /usr/local/bin"
	@echo "  make help     - Show this help message"

# Phony targets (not actual files)
.PHONY: all clean run install uninstall debug release help