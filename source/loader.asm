global loader             ;the entry symbol for ELF

   MAGIC_NUMBER equ 0x1BADB002    ;define the magic number constant
   FLASGS       equ 0x0           ;multiboot flags
   CHECKSUM     equ -MAGIC_NUMBER ;calculate the checksum
   section.text:
   align 4
         dd MAGIC_NUMBER
         dd FLAGS
         dd CHECKSUM 


    loader:
         mov eax , 
    