#include "framebuffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "input.h"

int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}

int max_of_two(int a, int b)
{
    return (a > b) ? a : b;
}

int factorial(int n)
{
    int result = 1;
    while (n > 1) {
        result *= n;
        n--;
    }
    return result;
}

/* ---- Task 3: test kernel for the framebuffer API ---- */
void kmain(void)
{
    unsigned char i;

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();

    /* fb_move + colours: a title in the middle of the screen */
    fb_set_color(FB_WHITE, FB_BLUE);
    fb_move(27, 1);
    fb_write("  Tiny OS - Framebuffer  ");

    /* strings and newlines */
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_move(0, 3);
    fb_write("Hello from C!\nThis is the second line.\n");

    /* the 16 colours as background blocks */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("Palette: ");
    for (i = 0; i < 16; i++) {
        fb_set_color(FB_BLACK, i);
        fb_write("  ");
    }
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("\n\n");

    /* numbers: decimal, negative, hexadecimal */
    fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
    fb_write("Decimal : ");
    fb_write_dec(12345);
    fb_write("  and  ");
    fb_write_dec(-42);
    fb_write("\nHex     : ");
    fb_write_hex(0xCAFEBABE);
    fb_write("\n\n");

    /* Task 2 functions called from C, results printed on screen */
    fb_set_color(FB_LIGHT_BROWN, FB_BLACK);
    fb_write("sum_of_three(1, 2, 3) = ");
    fb_write_dec(sum_of_three(1, 2, 3));
    fb_write("\nmax_of_two(7, 42)     = ");
    fb_write_dec(max_of_two(7, 42));
    fb_write("\nfactorial(5)          = ");
    fb_write_dec(factorial(5));
    fb_write("\n");

    /* fb_move again: put text at the bottom-right corner */
    fb_set_color(FB_LIGHT_MAGENTA, FB_BLACK);
    fb_move(60, 23);
    fb_write("cursor test (60,23)");

    /* leave the blinking cursor after a prompt */
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_move(0, 15);
    fb_write("> ");

    interrupts_install_idt();
    enable_hardware_interrupts();

    interrupts_install_idt();
    enable_hardware_interrupts();

    {
        char line[64];
        int n;

        fb_write("Type a line: ");
        n = readline(line, sizeof(line));
        fb_write("You typed (");
        fb_write_dec(n);
        fb_write(" chars): ");
        fb_write(line);
        fb_write("\n");

        fb_write("Type another: ");
        readline(line, 8);                 /* tiny buffer: tests the size limit */
        fb_write("Stored: ");
        fb_write(line);
        fb_write("\n");
    }
}

