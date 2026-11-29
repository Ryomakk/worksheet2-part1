#include "terminal.h"
#include "framebuffer.h"
#include "input.h"

#define LINE_SIZE 80
#define OS_VERSION "Tiny OS 0.2"

struct command {
    const char *name;
    const char *help;
    void (*function)(char *args);
};

static void cmd_help(char *args);
static void cmd_echo(char *args);
static void cmd_clear(char *args);
static void cmd_version(char *args);

static const struct command commands[] = {
    { "help",    "show available commands", cmd_help },
    { "echo",    "echo [text] - print the text", cmd_echo },
    { "clear",   "clear the screen", cmd_clear },
    { "version", "show the OS version", cmd_version },
};

#define COMMAND_COUNT ((int)(sizeof(commands) / sizeof(commands[0])))

/* 1 if the strings are equal, 0 otherwise */
static int str_equal(const char *a, const char *b)
{
    while (*a && *b) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

static void cmd_help(char *args)
{
    int i;
    (void)args;
    fb_write("Available commands:\n");
    for (i = 0; i < COMMAND_COUNT; i++) {
        fb_write("  ");
        fb_write(commands[i].name);
        fb_write(" - ");
        fb_write(commands[i].help);
        fb_write("\n");
    }
}

static void cmd_echo(char *args)
{
    fb_write(args);
    fb_write("\n");
}

static void cmd_clear(char *args)
{
    (void)args;
    fb_clear();
}

static void cmd_version(char *args)
{
    (void)args;
    fb_write(OS_VERSION "\n");
}

static void execute(char *line)
{
    char *command = line;
    char *args;
    int i;

    /* skip leading spaces */
    while (*command == ' ') {
        command++;
    }
    if (*command == '\0') {
        return;                         /* empty input */
    }

    /* split at the first space: command | args */
    args = command;
    while (*args && *args != ' ') {
        args++;
    }
    if (*args == ' ') {
        *args = '\0';
        args++;
        while (*args == ' ') {
            args++;
        }
    }

    for (i = 0; i < COMMAND_COUNT; i++) {
        if (str_equal(command, commands[i].name)) {
            commands[i].function(args);
            return;
        }
    }
    fb_write("Unknown command: ");
    fb_write(command);
    fb_write("\nType 'help' for a list.\n");
}

void terminal_run(void)
{
    char line[LINE_SIZE];

    fb_write(OS_VERSION "\nType 'help' for a list of commands.\n");
    for (;;) {
        fb_write("myos> ");
        readline(line, LINE_SIZE);
        execute(line);
    }
}