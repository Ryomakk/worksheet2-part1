#include "pic.h"
#include "io.h"

#define ICW1_INIT 0x10
#define ICW1_ICW4 0x01
#define ICW4_8086 0x01

/* Move the PIC interrupt numbers away from the CPU exceptions (0-31). */
void pic_remap(s32int offset1, s32int offset2)
{
    u8int mask1 = inb(PIC_1_DATA);   /* save the current masks */
    u8int mask2 = inb(PIC_2_DATA);

    outb(PIC_1_COMMAND, ICW1_INIT | ICW1_ICW4);  /* start initialisation */
    outb(PIC_2_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC_1_DATA, (u8int)offset1);            /* ICW2: vector offsets */
    outb(PIC_2_DATA, (u8int)offset2);
    outb(PIC_1_DATA, 0x04);                      /* ICW3: slave on IRQ2 */
    outb(PIC_2_DATA, 0x02);                      /* ICW3: cascade identity */
    outb(PIC_1_DATA, ICW4_8086);                 /* ICW4: 8086 mode */
    outb(PIC_2_DATA, ICW4_8086);

    outb(PIC_1_DATA, mask1);                     /* restore the masks */
    outb(PIC_2_DATA, mask2);
}

/* Tell the PIC the interrupt has been handled. */
void pic_acknowledge(u32int interrupt)
{
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_OFFSET + 7) {
        return;
    }
    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND, PIC_ACKNOWLEDGE);
    }
    outb(PIC_1_COMMAND, PIC_ACKNOWLEDGE);
}
