PORT ?= 45454
AS      = nasm
ASFLAGS = -f elf
CC      = gcc
CFLAGS  = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -nostartfiles -nodefaultlibs -fno-pie -Wall -Wextra -Werror \
          -Idrivers -c
LDFLAGS = -T source/link.ld -melf_i386

OBJECTS = loader.o kmain.o framebuffer.o io.o

all: os.iso

loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

io.o: drivers/io.s
	$(AS) $(ASFLAGS) $< -o $@

kmain.o: source/kmain.c drivers/framebuffer.h
	$(CC) $(CFLAGS) $< -o $@

framebuffer.o: drivers/framebuffer.c drivers/framebuffer.h drivers/io.h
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

# Curses mode so the framebuffer is shown in the terminal. Quit from a second
# terminal: telnet localhost 45454   then type: quit
run: os.iso
	qemu-system-i386 -display curses -monitor telnet::$(PORT),server,nowait \
		-serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

# The earlier non-graphical run, which just traces the CPU (Ctrl-C to stop)
trace: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run trace clean
