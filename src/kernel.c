#include "vga.h"

extern void gdt_load();

void kernel_main() {
    gdt_load();

    vga_clear();

    vga_write("NechiOS Terminal\n");

    while (1) {
        __asm__ volatile ("hlt");
    }
}
