
# ---- Configuration ----
MCU        = atmega328p
F_CPU      = 16000000UL
TARGET     = main

# Programmer: usbasp | arduino
PROGRAMMER = usbasp
PORT       =
BAUD       = 115200

# ---- Directories ----
SRC_DIR    = source
INC_DIR    = inc
BUILD_DIR  = build

# ---- Source files ----
SRC = $(SRC_DIR)/main.cpp \
      $(SRC_DIR)/lcd.cpp \
      $(SRC_DIR)/sensor.cpp

OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC))

ELF = $(BUILD_DIR)/$(TARGET).elf
HEX = $(BUILD_DIR)/$(TARGET).hex

# ---- Compiler ----
CXX      = avr-g++
OBJCOPY  = avr-objcopy
SIZE     = avr-size
AVRDUDE  = avrdude

CXXFLAGS = -mmcu=$(MCU) \
           -DF_CPU=$(F_CPU) \
           -Os \
           -std=c++11 \
           -Wall \
           -fno-exceptions \
           -fno-rtti \
           -ffunction-sections \
           -fdata-sections \
           -I$(INC_DIR)

LDFLAGS = -mmcu=$(MCU) \
          -Wl,--gc-sections

# ---- AVRDUDE ----
AVRDUDE_FLAGS = -p $(MCU) -c $(PROGRAMMER)

ifeq ($(PROGRAMMER),arduino)
    AVRDUDE_FLAGS += -P $(PORT) -b $(BAUD)
endif

# ---- Build ----
all: $(HEX) size

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile .cpp -> .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Link .o -> .elf
$(ELF): $(OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

# Convert .elf -> .hex
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Show memory usage
size: $(ELF)
	$(SIZE) --format=avr --mcu=$(MCU) $<

# Flash firmware
flash: $(HEX)
	$(AVRDUDE) $(AVRDUDE_FLAGS) -U flash:w:$(HEX):i

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Header dependencies
-include $(OBJ:.o=.d)

.PHONY: all size flash clean
