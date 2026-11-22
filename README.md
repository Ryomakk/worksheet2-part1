# worksheet2-Part 1

## Task 1


Task 1 - Booting a Tiny OS

1.1 Aim
Boot a kernel of my own with GRUB. The kernel does one thing write 0xCAFEBABE into the eax register. If I can show that this happened inside the emulated machine, I have shown that the machine booted from scratch into my code.

1.2 Project set-up
I created the repository in the SCCT Github organisation and set up the structure 

![alt text](image-1.png)
This screenshot shows the directory structures of the ISO directory. It confirms that the required GRUB directory files and the compiled kernel (kernel.elf) are in the correct locations.






1.3 Implementation
    Step 1-The kernel (source/loader.asm)
     I wrote the kernel in assembly, because without a C stack or library there is nothing else to write it in.

     mov copies a value into register; eax is a 32-bit general-purpose CPU register. i chose 0xCAFEBABE because it is a distinctive value that is easy to find in a trace. The .loop jummps to itself forever: if the kernel just ended, the CPU would carry on executing whatever bytes follow in memory.

     GRUB looks for this header before it jumps to the code, to check it is loading an OS and not random data. The checksum makes magic + flags + checksum equal zero, which is how GRUB validates the header. Without it GRUB refuses to boot the file.

    Step 2-The linker script (source/link.ld)
     ENTRY(loader) makes the loader label the entry point.
     . = 0x00100000 puts the kernel at 1 MB. Memory below 1 MB is used by GRUB, the BIOS and memory-mapped I/O, so the kernel has to sit above it.

    Step 3 - GRUB configuration(iso/boot/grub/menu.lst)
     default = 0 and timeout = 0 make GRUB boot the first entry immediately, and kernel/boot/kernel.elf tells it where the kernel is on the ISO. I also copied /opt/os/stage2_eltorito, the GRUB Legacy boot image, into iso/boot/grub/

    Step 4 - Builiding the ISO. I created the image with genisoimage

    genisoimage -R
                -b boot/grub/stage2_eltorito
                -no-emul-boot
                -boot-load-size 4
                -A os
                -input-charset utf8
                -quiet
                -boot-info-table
                -o os.iso
                iso

    -b names the boot image, -no-emul-boot and -boot-load-size 4 make the BIOS load it directly rather than emulate a disk, and -boot-info-table lets GRUB find its own files.
    Before building I checked that iso/mached the layout the worksheet requires(boot/grub/menu.lst,boot/grub/stage2_eltorito,boot/kernel.elf)

1.4 Testing
    I used QEMU insted of real hardware, so I could boot the OS in a window I can close and also have QEMU trace every CPU step to file. make run execute;
    
    qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

    Because the kernel loops foreever, I let it run for a few sseconds and stopped it with Ctrl-C. Then I ran make check, which searches the log for EAX=cafebabe

    ![alt text](image-3.png)

    




What I learned from task 1
 A kernel needs a multiboot header, or the boot ioader will load it
 The linker script decides where code sits in memory, which is why it has to start at 1 MB
 A CPU trace is a way to verify behaviour even when the program produce no visible output.
