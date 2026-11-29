global load_idt

; load_idt - loads the interrupt descriptor table (IDT)
; stack: [esp + 4] the address of the IDT structure
;        [esp    ] the return address
load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
