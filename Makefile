PORT ?= 45454
AS      = nasm
ASFLAGS = -f elf
CC      = gcc
CFLAGS  = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -nostartfiles -nodefaultlibs -fno-pie -Wall -Wextra -Werror \
          -Idrivers -c
CFLAGS += $(CFLAGS_EXTRA)
LDFLAGS = -T source/link.ld -melf_i386

OBJECTS = loader.o kmain.o framebuffer.o io.o pic.o \
          hardware_interrupt_enabler.o interrupt_handlers.o interrupt_asm.o \
          interrupts.o keyboard.o input.o terminal.o

all: os.iso

loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

kmain.o: source/kmain.c drivers/framebuffer.h
	$(CC) $(CFLAGS) $< -o $@

%.o: drivers/%.c $(wildcard drivers/*.h)
	$(CC) $(CFLAGS) $< -o $@

%.o: drivers/%.s
	$(AS) $(ASFLAGS) $< -o $@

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

# Curses mode. Quit from a second terminal: telnet localhost 45454, then: quit
run: os.iso
	qemu-system-i386 -display curses -monitor telnet::$(PORT),server,nowait \
		-serial mon:stdio -boot d -cdrom os.iso -m 32

# Same as run, but also writes a CPU trace (the file gets very large)
run-trace: os.iso
	qemu-system-i386 -display curses -monitor telnet::$(PORT),server,nowait \
		-serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

# The earlier non-graphical run, which just traces the CPU (Ctrl-C to stop)
trace: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

# Task 1 (minimal kernel) from Part 1
task1:
	$(MAKE) -C examples/task1 run

clean:
	rm -f *.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run run-trace trace task1 clean

# Task 2 demo: results of sum_of_three / max_of_two / factorial stay on screen
task2:
	$(MAKE) clean
	$(MAKE) CFLAGS_EXTRA=-DTASK2_DEMO os.iso
	$(MAKE) run PORT=47123

.PHONY: task2
