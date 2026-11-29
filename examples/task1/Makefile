all: os.iso

OBJECTS = loader.o kmain.o framebuffer.o io.o pic.o \
          hardware_interrupt_enabler.o interrupt_handlers.o interrupt_asm.o \
          interrupts.o keyboard.o

loader.o: loader.asm
	nasm -f elf loader.asm -o loader.o

kernel.elf: loader.o link.ld
	ld -T link.ld -melf_i386 loader.o -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f *.o kernel.elf os.iso logQ.txt iso/boot/kernel.elf

.PHONY: all run clean
