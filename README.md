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



![alt text](image.png)


Task 2
2.1 Aim
 In Task 1 the kernel was pure assembly. The aim of Task 2 is tolet loader.asm call functions written in C, so that from now on most of the OS can be written in C. I implemented sum_of_three from the book and two further functions of my own, max_of_two and factorial.

2.2 Implementation
    Step 1 - The C function (source/kmain.c)
    I chose max_of_two (a branch) and factorial (a loop) because they use different kinds of C code from the simple addition in sum_of_three.


    Step 2 - Setting up a stack (source/loader.asm) C functions keep their arguments, return address and local variables on the stack, but at boot there is no stack. I reserved 4 KB in the .bss section and pointed esp at the end of it, because the x86 stack grows.
    . bss only reserves space and takes no room in the kernel file.

    Step 3 - Calling C. The C calling convention passs arguments on the stack in reverse order, return the result in eax, and leaves the caller to remove the arguments again. For sum_of_three(0x100,0x200,0x300)

    I call max_of_two(7,42) and factorial(5) in the same way and keep the resultsin esi and edi. Saving each result in its own register means I can see all three in the QEMU trace afterwards.

    Step 4 - Extending the Makefile. i added a rule to compile the C file and added kmain.o to the objects that are linked.

    The flags are needed because the kernel has no C library, no startup code and no stack protector support: - m32 builds 32-bit code to match -melf_i386, and -nostdlib -nostadinc-nostarfiles -nodefaultilibs -fno-builtin stop the compiler from relying on anything that does not exist yet. -Wall -Werror turn warnings into error so mistake are caught at build time.

3.3 Testing 

   I rebuilt from scratch and checked that the C functions were linked into the kernel:

  make clean && make 
  nm kernel.elf | rep -E "sum_of_three | max_of_two |factorial"

  make and nm output.

  Then I ran the OS with make run, stopped it after a few seconds, and scratched the trace for the line where all three results are present together:

  grep -B1 -E "ESI=000002a EDI=0000078" logQ.txt | head -3

  trace showing the results

  Thetrace shows
   EBX=000000600-sum_of_three returned 0x600
   ESI=000002a-max_of_two(7,42) returned 42
   EDI-00000078-factorial(5) return 120
   ESP=00102000-this is kernel_stack + 4096, the original top of my stack. it shows every push was balanced by add esp, so the stack was left clean after the three cells.

   All three C functions were called from assembly and returned the expected values.


3.4 What I learned
  Finding reliable evidence in the log. My first search, EBX=00000600, also matched lines from before my kernel started, which come from GRUB and the BIOS (for example EAX=000f4a28 EBX=00000600). Those lines do not prove my code worked. So I searched for the line where ESI=0000002a and EDI=00000078 appear together with EBX=00000600, which only happens after all three of my calls have finished.
Why a stack is needed. C cannot run without a stack, and nothing sets one up at boot. Reserving it in .bss and setting esp before the first call is what makes calling C possible at all.





4.Task 3 - Framebuffer
4.1 Aim
 Give the kernel its first output. I wrote aa framebuffer driver in drivers/ and extended it into a small 2D text API: move the cursor to (x,y), print strings and numbers, set the text colour and clear the screen. I then wrote a test kernel that uses every function.

4.2 Implementation
The text-mode framebuffer is mapped at address 0xB8000. The screen is 80 column sby 25 rows,and each cell
is 16 bit value, so writing to memory changes what is on the screen;

'''
bits 15-12 background colour
bits 11-8  foreground colour 
bits 7-0   ASCII code
'''

'''c
define FB_ADDRESS 0x000B8000
static volatile unsigned short *const fb = (volatile unsigned short *)FB_ADDRESS;

fb[cursor_y * FB_COLS + cursor_x] = make_cell(c, color);
'''

The pointer is volatile so the compiler does not optimise the writes away, because they have an effect on the hardware that the compiler cannot see.

I/O ports: moving the cursor. The blinking cursor is not part of the memory buffer. It is controlled through two I/O ports, 0x3D4 (command) and 0x3D5 (data). I send the cursor position, y * 80 + x, as two bytes: first the command 14 followed by the high byte, then command 15 followed by the low byte.

'''c
outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);
outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
outb(FB_DATA_PORT, pos & 0x00FF);
'''

C has no way to execute the x86 out instruction, so I wrote outb (and inb) in assembly in drivers/io.s and call them from C using the same stack convention as in Task 2: the arguments are on the stack, so outb reads the port from [esp + 4] and the data from [esp + 8] and executes out dx, al.

Makefile and running in QEMU. I added rules for framebuffer.c and io.s, and -Idrivers so that #include "framebuffer.h" works. The run rule now starts QEMU in curses mode so that the framebuffer is drawn in the terminal, with a telnet monitor so that QEMU can be stopped:

'''
run: os.iso
	qemu-system-i386 -display curses -monitor telnet::$(PORT),server,nowait \
		-serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt
'''

In curses mode QEMU takes over the terminal, so Ctrl-C no longer works. I quit from a second terminal:

'''
telnet localhost 45454
quit
'''

The monitor port defaults to 45454 as in the worksheet. On a shared machine this port can already be in use, so I made it a variable that can be changed with make run PORT=47123 (then connect with telnet localhost 47123). I kept the old non-graphical run as make trace.

![alt text](image.png)

4.3 Testing and evidence
source/kmain.c is my test kernel. loader.asm sets up the stack and calls kmain. The test uses every function in the API:
    fb_clear and fb_set_color to start with a clean screen and a title with a different background colour.
    fb_move to put the title in the middle of the screen, a text at the bottom right (60, 23), and the final cursor position (0, 15).
    fb_write with \n for strings and multiple lines.
    A loop that prints all 16 colours as background blocks.
    fb_write_dec with a positive and a negative number, and fb_write_hex with 0xCAFEBABE.
    The three C functions from Task 2, with their results printed on screen.

Task 3 running in QEMU
The screenshot shows:
    The title Tiny OS - Framebuffer in a different colour, positioned with fb_move.
    The two green lines, so \n works.
    The palette of background colours.
    12345 and -42 in decimal, and 0xCAFEBABE in hex.
    sum_of_three = 6, max_of_two = 42 and factorial = 120, the Task 2 functions returning the correct results.
    cursor test (60,23) at the bottom right, so fb_move also works far from the top left.
    The blinking cursor right after >  at row 15, which shows that the cursor position written through the I/O ports is correct.
    After the test the kernel returns to the jmp .loop in loader.asm, so the screen stays as it is. Nothing reacts to the keyboard yet, because that is Part 2.

4.4 Problems and what I learned
    ・Port 45454 was already in use. make run failed with "Address already in use". pgrep showed that none of my own QEMU processes were running, so another user on the shared machine was using the port. I changed the Makefile to take the port from a PORT variable.
    I could not see the whole screen. The VS Code terminal panel was smaller than the 80x25 framebuffer, so the top of the screen was cut off even though the code was correct. Maximising the panel fixed it.
    Two palette blocks look missing. Colour 0 (black) and colour 8 (dark grey) are drawn in nearly the same colour as the terminal background, so the 16 blocks look like 7 + gap + 7. The title also appears purple rather than blue, because the terminal theme decides how curses maps the colours.
