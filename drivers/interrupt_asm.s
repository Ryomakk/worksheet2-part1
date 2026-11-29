extern interrupt_handler

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0            ; dummy error code
    push dword %1           ; interrupt number
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1           ; interrupt number (CPU already pushed the error code)
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    ; push in reverse order of struct cpu_state (eax is the first member)
    push edi
    push esi
    push ebp
    push edx
    push ecx
    push ebx
    push eax

    call interrupt_handler

    pop eax
    pop ebx
    pop ecx
    pop edx
    pop ebp
    pop esi
    pop edi

    add esp, 8              ; remove the interrupt number and the error code
    iret

no_error_code_interrupt_handler 33   ; keyboard (IRQ1 remapped to 0x21)

section .note.GNU-stack noalloc noexec nowrite progbits
