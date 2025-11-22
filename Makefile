# File:   Makefile
# Author: Darsh Gandhi - dga86, Elvis Zhang - zzh182
# Date:   13/10/2025
# Descr:  Makefile for game

# Definitions.
CC = avr-gcc
CFLAGS = -mmcu=atmega32u2 -Os -Wall -Wstrict-prototypes -Wextra -g -I. -I../../utils -I../../fonts -I../../drivers -I../../drivers/avr
OBJCOPY = avr-objcopy
SIZE = avr-size
DEL = rm


# Default target.
all: game.out

# Compile: create object files from C source files.

# Main game logic and entry point
game.o: game.c ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

# AVR system initialization functions
system.o: ../../drivers/avr/system.c ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

# Navigation switch (joystick) input handling
navswitch.o: ../../drivers/navswitch.c ../../drivers/navswitch.h
	$(CC) -c $(CFLAGS) $< -o $@

# LED matrix control driver
ledmat.o: ../../drivers/ledmat.c ../../drivers/ledmat.h
	$(CC) -c $(CFLAGS) $< -o $@

# Paddle module for player movement and rendering
paddle.o: paddle.c paddle.h
	$(CC) -c $(CFLAGS) $< -o $@

# Ball module for ball physics and behavior
ball.o: ball.c ball.h
	$(CC) -c $(CFLAGS) $< -o $@

# Pacer utility for timing and task scheduling
pacer.o: ../../utils/pacer.c ../../utils/pacer.h
	$(CC) -c $(CFLAGS) $< -o $@

# AVR timer setup and interrupt configuration
timer.o: ../../drivers/avr/timer.c ../../drivers/avr/timer.h
	$(CC) -c $(CFLAGS) $< -o $@

# Game display logic (custom wrapper for LED updates)
game_display.o: game_display.c game_display.h
	$(CC) -c $(CFLAGS) $< -o $@

# Infrared UART communication driver
ir_uart.o: ../../drivers/avr/ir_uart.c ../../drivers/avr/ir_uart.h
	$(CC) -c $(CFLAGS) $< -o $@

# USART1 serial communication driver
usart1.o: ../../drivers/avr/usart1.c ../../drivers/avr/usart1.h
	$(CC) -c $(CFLAGS) $< -o $@

# Timer0 driver for base timing functionality
timer0.o: ../../drivers/avr/timer0.c ../../drivers/avr/timer0.h
	$(CC) -c $(CFLAGS) $< -o $@

# Prescaler configuration for timer frequency control
prescale.o: ../../drivers/avr/prescale.c ../../drivers/avr/prescale.h
	$(CC) -c $(CFLAGS) $< -o $@

# Packet handling and encoding/decoding for IR communication
packet.o: packet.c packet.h
	$(CC) -c $(CFLAGS) $< -o $@

# Power-up logic for game bonuses and effects
powerup.o: powerup.c powerup.h
	$(CC) -c $(CFLAGS) $< -o $@

# TinyGL core rendering library for text and graphics
tinygl.o: ../../utils/tinygl.c ../../utils/font.h ../../utils/tinygl.h ../../drivers/display.h
	$(CC) -c $(CFLAGS) $< -o $@

# Display driver used by TinyGL for pixel rendering
utils_display.o: ../../drivers/display.c ../../drivers/display.h
	$(CC) -c $(CFLAGS) $< -o $@

# Font data and rendering helpers used by TinyGL
font.o: ../../utils/font.c ../../utils/font.h
	$(CC) -c $(CFLAGS) $< -o $@


# Link: create ELF output file from object files.
OBJS = \
	game.o system.o navswitch.o ledmat.o paddle.o ball.o pacer.o \
	timer.o game_display.o ir_uart.o usart1.o timer0.o prescale.o \
	packet.o powerup.o tinygl.o utils_display.o font.o utils_display.o font.o

game.out: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lm
	$(SIZE) $@


# Target: clean project.
.PHONY: clean
clean: 
	-$(DEL) *.o *.out *.hex


# Target: program project.
.PHONY: program
program: game.out
	$(OBJCOPY) -O ihex game.out game.hex
	dfu-programmer atmega32u2 erase; dfu-programmer atmega32u2 flash game.hex; dfu-programmer atmega32u2 start


