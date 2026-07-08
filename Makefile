# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = streaming_optimizer

# Default rule: compile
all: compile

compile:
	$(CC) $(CFLAGS) src/main.c -o $(TARGET) -lm

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all compile clean
