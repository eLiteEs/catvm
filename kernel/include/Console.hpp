/*
 * CatVM - Kernel-level Virtual Machine for programming languages.
 * Copyright (C) 2026 Blas Fernández
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */

#pragma once

#include <stdint.h>

#define VGA_COLOR_BLACK		    0
#define VGA_COLOR_BLUE		    1
#define VGA_COLOR_GREEN		    2
#define VGA_COLOR_CYAN		    3
#define VGA_COLOR_RED		    4
#define VGA_COLOR_MAGENTA	    5
#define VGA_COLOR_BROWN		    6
#define VGA_COLOR_LIGHT_GREY	7
#define VGA_COLOR_DARK_GREY	    8
#define VGA_COLOR_LIGHT_BLUE	9
#define VGA_COLOR_LIGHT_GREEN   10
#define VGA_COLOR_LIGHT_CYAN	11
#define VGA_COLOR_LIGHT_RED	    12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_YELLOW		14
#define VGA_COLOR_WHITE		    15

class Console {
public:
    static void clearScreen();
    static void setColor(uint8_t newColor);
    static void putChar(char c);
    static void write(const char* str);
    static void write(char c);
    static void write(uint8_t value);
    static void write(bool value);
    static void writeInt(int value);
    static void write(int value);

    static void println(); // fin de línea sin argumentos
    template<typename T, typename... Args>
    static void println(T first, Args... rest);

    static char* readLine();
    static void updateLineBufferDisplay(int cursor, int length);
    static char* readLine(char* buffer, int maxLength);
    static int readLineBuf(char* buffer, int maxLength);

    static void write(const char* str, uint8_t fg);
    static void write(const char* str, uint8_t fg, uint8_t bg);
    static void enable_cursor(uint8_t start, uint8_t end);
    static void set_cursor(uint16_t pos);
    static void set_cursor(uint8_t row, uint8_t col);
    static void enable_cursor_blink();

private:
    static const uint16_t VGA_WIDTH  = 80;
    static const uint16_t VGA_HEIGHT = 25;
    static const int MAXLEN = 256;

    static uint16_t  cursorPos;
    static uint8_t   color;
    static uint16_t* vgaBuffer;
    static char      lineBuffer[MAXLEN];

    static void updateCursor();
    static void scroll();

    static void itoa(int value, char* str, int base); // 👈 añade esta
};

// Implementación de la plantilla en el header
template<typename T, typename... Args>
void Console::println(T first, Args... rest) {
    write(first);
    println(rest...);
}
