bits 32

global gdt_load

gdt_start:
    dq 0

code_segment:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00

data_segment:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ code_segment - gdt_start
DATA_SEG equ data_segment - gdt_start

gdt_load:
    cli

    lgdt [gdt_descriptor]

    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    jmp CODE_SEG:flush

flush:
    cld
    ret
