AS      = nasm
ASFLAGS = -f elf
CC      = gcc
CFLAGS  = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -nostartfiles -nodefaultlibs -fno-pie -Wall -Wextra -Werror -c
LDFLAGS = -T source/link.ld -melf_i386

OBJECTS = loader.o kmain.o

all: os.iso

loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

kernel.elf: $(OBJECTS) source/link.ld
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

iso/boot/grub/stage2_eltorito:
	cp /opt/os/stage2_eltorito iso/boot/grub/

os.iso: kernel.elf iso/boot/grub/stage2_eltorito
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean
