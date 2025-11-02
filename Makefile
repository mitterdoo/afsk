# Toolchain
CC       := gcc
LINK	 := gcc

OUTPUT	 := same

# Directories
SRC_DIR   := src
BIN_DIR   := bin
BUILD_DIR := build
INCL_DIR  := include
LIB_DIR   := lib

# flags
LDFLAGS   := -L$(LIB_DIR) -lm
CFLAGS    := -I$(INCL_DIR)

# Gather all .c and .asm sources under src/
C_SRCS    := $(wildcard $(SRC_DIR)/*.c)
# ASM_SRCS  := $(wildcard $(SRC_DIR)/*.asm)

# For each source, produce a corresponding .o in build/
C_OBJS    := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SRCS))
ASM_OBJS  := $(patsubst $(SRC_DIR)/%.asm,$(BUILD_DIR)/%.o,$(ASM_SRCS))

# All object files
OBJS      := $(C_OBJS) $(ASM_OBJS)

# Default target
.PHONY: all
all: $(BUILD_DIR) bin

bin: $(OBJS)
	$(LINK) $(LDFLAGS) -o $(BIN_DIR)/$(OUTPUT) $(OBJS)

# Ensure build directory exists before building .o files
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile C sources
# Note the order-only prerequisite '|' ensures build dir is created first
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble ASM sources
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm | $(BUILD_DIR)
	$(AS) $(ASFLAGS) $< -o $@

# Remove build directory and all generated files
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: run
run: all
	$(BIN_DIR)/$(OUTPUT)

