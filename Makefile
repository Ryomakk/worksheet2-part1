AS      = nasm
ASFLAGS = -f elf
LD      = ld
LDFLAGS = -T source/link.ld -melf_i386

OBJECTS = source/loader.o

all: os.iso

source/%.o: source/%.asm
	$(AS) $(ASFLAGS) $< -o $@

kernel.elf: $(OBJECTS) source/link.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

iso/boot/kernel.elf: kernel.elf
	cp kernel.elf iso/boot/kernel.elf

iso/boot/grub/stage2_eltorito:
	cp /opt/os/stage2_eltorito iso/boot/grub/stage2_eltorito

os.iso: iso/boot/kernel.elf iso/boot/grub/stage2_eltorito iso/boot/grub/menu.lst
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
	rm -f source/*.o kernel.elf os.iso logQ.txt iso/boot/kernel.elf