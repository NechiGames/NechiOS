#include "vga.h"
#include <stdint.h>

static volatile uint16_t* const VGA_MEMORY = (volatile uint16_t*)0xB8000;

static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

static uint8_t WhiteOnBlackColor = 0x07;

void vga_clear(void) {
    for (uint16_t y = 0; y < VGA_HEIGHT; y++) {
        for (uint16_t x = 0; x < VGA_WIDTH; x++) {
            VGA_MEMORY[y * VGA_WIDTH + x] = ((uint16_t)WhiteOnBlackColor << 8) | ' ';
        }
    }

    cursor_x = 0;
    cursor_y = 0;
}

void vga_putc(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }

    VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] = ((uint16_t)WhiteOnBlackColor << 8) | (uint8_t)c;

    cursor_x++;

    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
}

void vga_write(const char *str) {
    while (*str) {
        vga_putc(*str);
        str++;
    }
}
