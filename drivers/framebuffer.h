#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define FB_COLS 80
#define FB_ROWS 25

/* The 16 colours of the VGA text mode palette. */
enum fb_color {
    FB_BLACK = 0, FB_BLUE, FB_GREEN, FB_CYAN,
    FB_RED, FB_MAGENTA, FB_BROWN, FB_LIGHT_GREY,
    FB_DARK_GREY, FB_LIGHT_BLUE, FB_LIGHT_GREEN, FB_LIGHT_CYAN,
    FB_LIGHT_RED, FB_LIGHT_MAGENTA, FB_LIGHT_BROWN, FB_WHITE
};

/* Clear the whole screen with the current colours and move the cursor to (0,0). */
void fb_clear(void);

/* Move the cursor to column x (0-79), row y (0-24). Out-of-range values are clamped. */
void fb_move(unsigned short x, unsigned short y);

/* Set the foreground and background colour used by all later output. */
void fb_set_color(unsigned char fg, unsigned char bg);

/* Write one character at the cursor and advance. Handles \n \r \t \b, wrapping and scrolling. */
void fb_putc(char c);

/* Write a zero-terminated string. */
void fb_write(const char *str);

/* Write a signed number in decimal. */
void fb_write_dec(int n);

/* Write an unsigned number in hexadecimal, as 0x followed by 8 digits. */
void fb_write_hex(unsigned int n);

#endif
