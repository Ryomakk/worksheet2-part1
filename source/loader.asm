global loader                   ; the entry symbol for ELF
extern sum_of_three             ; C functions in kmain.c
extern max_of_two
extern factorial

MAGIC_NUMBER      equ 0x1BADB002
FLAGS             equ 0x0
CHECKSUM          equ -MAGIC_NUMBER
KERNEL_STACK_SIZE equ 4096      ; size of the stack in bytes

section .bss
align 4
kernel_stack:                   ; label at the start of the reserved memory
    resb KERNEL_STACK_SIZE

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; stack grows downwards

    push dword 0x300            ; arguments are pushed in reverse order
    push dword 0x200
    push dword 0x100
    call sum_of_three           ; result in eax
    add esp, 12                 ; remove the arguments from the stack
    mov ebx, eax                ; keep result in ebx (expect 0x600)

    push dword 42
    push dword 7
    call max_of_two
    add esp, 8
    mov esi, eax                ; keep result in esi (expect 0x2a)

    push dword 5
    call factorial
    add esp, 4
    mov edi, eax                ; keep result in edi (expect 0x78)

.loop:
    jmp .loop                   ; loop forever
