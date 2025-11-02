# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -m64
CPPFLAGS = -I include
LDFLAGS =
LDLIBS =

# Source and object files
# MODIFICAT: Busca fitxers .cpp a 'src' i a totes les seves subcarpetes
SRCS = $(shell find src -name '*.cpp')
TARGET_NAME = main

# Default to debug build
BUILD_TYPE ?= debug

ifeq ($(BUILD_TYPE), release)
    # Release build settings
    CXXFLAGS += -O3
    BUILD_DIR = bin/release
else
    # Debug build settings
    CXXFLAGS += -g
    BUILD_DIR = bin/debug
endif

OBJS = $(patsubst src/%.cpp, $(BUILD_DIR)/obj/%.o, $(SRCS))
TARGET = $(BUILD_DIR)/$(TARGET_NAME)

# Platform-specific settings
ifeq ($(OS), Windows_NT)
    # Windows settings
    SDL2_PATH = C:/SDL2-w64
    CPPFLAGS += -I $(SDL2_PATH)/include
    LDFLAGS += -L $(SDL2_PATH)/lib
    LDLIBS += -lmingw32 -lSDL2main -lSDL2 -lSDL2_image
    RUN_CMD = start $(TARGET)
    RM = del /Q /F
    MKDIR_P = mkdir
    # Convert forward slashes to backslashes for Windows commands
    TARGET_WIN = $(subst /,\,$(TARGET))
    BUILD_DIR_WIN = $(subst /,\,$(BUILD_DIR))
    OBJ_DIR_WIN = $(subst /,\,$(BUILD_DIR)\obj)
else
    # macOS/Linux settings (default)
    SDL2_PATH ?= /opt/homebrew/opt/sdl2
    CPPFLAGS += -I $(SDL2_PATH)/include/
    LDFLAGS += -L $(SDL2_PATH)/lib
    LDLIBS += -lSDL2 -lSDL2_image
    RUN_CMD = ./$(TARGET)
    RM = rm -f
    MKDIR_P = mkdir -p
endif

.PHONY: all clean run debug release

all: $(TARGET)

# Rule to link the executable
$(TARGET): $(OBJS)
	@echo "Linking $@..."
	$(CXX) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

# Rule to compile source files into object files
# MODIFICAT: Crea la carpeta de destí de l'objecte abans de compilar
$(BUILD_DIR)/obj/%.o: src/%.cpp
	@echo "Compiling $<..."
	@$(MKDIR_P) $(dir $@)
	$(CXX) -c $< -o $@ $(CXXFLAGS) $(CPPFLAGS)

# Create build directories
$(BUILD_DIR):
ifeq ($(OS), Windows_NT)
	@if not exist $(BUILD_DIR_WIN) $(MKDIR_P) $(BUILD_DIR_WIN)
else
	$(MKDIR_P) $@
endif

# Build and run
run: all
	@echo "Running $(TARGET)..."
	$(RUN_CMD)

# Specific build type targets
debug:
	$(MAKE) all BUILD_TYPE=debug

release:
	$(MAKE) all BUILD_TYPE=release

# Clean up build files
clean:
ifeq ($(OS), Windows_NT)
	@if exist bin $(RM) bin\* /S /Q
else
	@echo "Cleaning up..."
	$(RM) -r bin
endif