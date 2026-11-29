#include "input.h"

if (ascii != 0) {
    input_put((char)ascii);
}

#include "framebuffer.h"
...
        if (c == '\n') {
            fb_putc('\n');
            break;
        }
        if (c == '\b') {
            if (len > 0) {
                len--;
                fb_putc('\b');
            }
            continue;
        }
        if (len < size - 1) {
            buf[len++] = c;
            fb_putc(c);
        }