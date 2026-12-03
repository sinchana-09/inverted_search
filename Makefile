# Compiler and Flags
CC = gcc
CFLAGS = -Wall -g

# Target Executable Name
TARGET = inverted_search

# Automatically find all .c source files in the current directory
SRCS = $(wildcard *.c)

# Generate object file names from source files (.c -> .o)
OBJS = $(SRCS:.c=.o)

# Default rule: build the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)
	@echo "INFO: Build successful! Run with ./$(TARGET) <file1.txt> <file2.txt> ..."

# Rule for compiling individual .c files into .o object files
%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule: remove old binaries, object files, and backup files to reset
clean:
	rm -f $(OBJS) $(TARGET) a.out backup.txt

# Phony targets to prevent conflicts with files named 'clean'
.PHONY: clean