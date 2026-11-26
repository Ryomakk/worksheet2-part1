#include "framebuffer.h"
#include "io.h"

/* The framebuffer is memory-mapped at 0xB8000. Each cell is 16 bits:
 *   bits 15-12 background, bits 11-8 foreground, bits 7-0 ASCII code. */
#define FB_ADDRESS 0x000B8000

/* The cursor is controlled through I/O ports. */
#define FB_COMMAND_PORT      0x3D4
#define FB_DATA_PORT         0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static volatile unsigned short *const fb = (volatile unsigned short *)FB_ADDRESS;

static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char  color    = (FB_BLACK << 4) | FB_LIGHT_GREY;

static unsigned short make_cell(char c, unsigned char attr)
{
    return (unsigned short)(((unsigned short)attr << 8) | (unsigned char)c);
}

/* Tell the hardware where the blinking cursor is. */
static void update_cursor(void)
{
    unsigned short pos = (unsigned short)(cursor_y * FB_COLS + cursor_x);

    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (unsigned char)((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, (unsigned char)(pos & 0x00FF));
}

/* Move every row up by one and blank the last row. */
static void scroll(void)
{
    unsigned int i;

    for (i = 0; i < (unsigned int)(FB_ROWS - 1) * FB_COLS; i++) {
        fb[i] = fb[i + FB_COLS];
    }
    for (i = (unsigned int)(FB_ROWS - 1) * FB_COLS; i < (unsigned int)FB_ROWS * FB_COLS; i++) {
        fb[i] = make_cell(' ', color);
    }
    cursor_y = FB_ROWS - 1;
}

void fb_clear(void)
{
    unsigned int i;

    for (i = 0; i < (unsigned int)FB_ROWS * FB_COLS; i++) {
        fb[i] = make_cell(' ', color);
    }
    cursor_x = 0;
    cursor_y = 0;
    update_cursor();
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_COLS) {
        x = FB_COLS - 1;
    }
    if (y >= FB_ROWS) {
        y = FB_ROWS - 1;
    }
    cursor_x = x;
    cursor_y = y;
    update_cursor();
}

void fb_set_color(unsigned char fg, unsigned char bg)
{
    color = (unsigned char)(((bg & 0x0F) << 4) | (fg & 0x0F));
}

static void put_char_no_cursor(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x = (unsigned short)((cursor_x / 4 + 1) * 4);
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            fb[cursor_y * FB_COLS + cursor_x] = make_cell(' ', color);
        }
    } else {
        fb[cursor_y * FB_COLS + cursor_x] = make_cell(c, color);
        cursor_x++;
    }

    if (cursor_x >= FB_COLS) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= FB_ROWS) {
        scroll();
    }
}

void fb_putc(char c)
{
    put_char_no_cursor(c);
    update_cursor();
}

void fb_write(const char *str)
{
    while (*str != '\0') {
        put_char_no_cursor(*str);
        str++;
    }
    update_cursor();
}

void fb_write_dec(int n)
{
    char buf[11];
    int i = 0;
    unsigned int u;

    if (n < 0) {
        fb_putc('-');
        u = 0u - (unsigned int)n;
    } else {
        u = (unsigned int)n;
    }

    if (u == 0) {
        fb_putc('0');
        return;
    }

    while (u > 0) {
        buf[i++] = (char)('0' + (u % 10));
        u /= 10;
    }
    while (i > 0) {
        fb_putc(buf[--i]);
    }
}

void fb_write_hex(unsigned int n)
{
    static const char digits[] = "0123456789ABCDEF";
    int shift;

    fb_write("0x");
    for (shift = 28; shift >= 0; shift -= 4) {
        fb_putc(digits[(n >> shift) & 0xF]);
    }
}
