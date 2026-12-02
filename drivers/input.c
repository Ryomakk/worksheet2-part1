#include "input.h"
#include "framebuffer.h"

static volatile char buffer[INPUT_BUFFER_SIZE];
static volatile u32int head = 0;   /* written by the interrupt handler */
static volatile u32int tail = 0;   /* written by getc */

int input_put(char c)
{
    u32int next = (head + 1) % INPUT_BUFFER_SIZE;
    if (next == tail) {
        return 0;                  /* full: drop the character */
    }
    buffer[head] = c;
    head = next;
    return 1;
}

int input_try_getc(void)
{
    char c;
    if (head == tail) {
        return -1;                 /* empty */
    }
    c = buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;
    return (unsigned char)c;
}

char getc(void)
{
    int c;
    while ((c = input_try_getc()) < 0) {
        __asm__ volatile ("hlt");  /* sleep until the next interrupt */
    }
    return (char)c;
}

int readline(char *buf, int size)
{
    int len = 0;
    char c;

    if (size <= 0) {
        return 0;
    }
    for (;;) {
        c = getc();
        if (c == '\n') {
            fb_putc('\n');            /* echo newline */
            break;
        }
        if (c == '\b') {
            if (len > 0) {
                len--;
                fb_putc('\b');        /* erase on screen too */
            }
            continue;
        }
        if (len < size - 1) {         /* leave room for '\0' */
            buf[len++] = c;
            fb_putc(c);               /* echo character */
        }
    }
    buf[len] = '\0';
    return len;
}
