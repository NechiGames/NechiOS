#ifndef SRC_VGA_H
#define SRC_VGA_H

#include <stdint.h>

#define VGA_WIDTH   80
#define VGA_HEIGHT  25

void vga_clear(void);
void vga_putc(char c);
void vga_write(const char* str);

#endif
