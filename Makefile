# Compiler and flags
CC = gcc
CFLAGS = -Wall -Werror -std=c17

# Directories
SRC_DIR = src
BIN_DIR = bin
MODULES_DIR = $(SRC_DIR)/modules

# Source files
SRC = $(wildcard $(SRC_DIR)/*.c $(MODULES_DIR)/*/*.c)
OBJ = $(SRC:.c=.o)

# Target executable
TARGET = $(BIN_DIR)/main

# Default rule
all: $(TARGET)

# Create bin directory if it doesn't exist, then compile and link
$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# Rule to compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Run the program
run: all
	./$(TARGET)

# Clean up generated files
clean:
	rm -f $(OBJ) $(TARGET)
