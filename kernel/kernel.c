
/*
 * potatoOS Kernel v0.1
 * Basic command-line interface
 */

#include "keyboard.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define VGA_MEMORY ((volatile u16*)0xB8000)
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

#define COLOR_WHITE 0x0F
#define COLOR_GREEN 0x0A
#define COLOR_RED   0x0C

static u32 cursor_x = 0;
static u32 cursor_y = 0;
static u8 color = COLOR_WHITE;

/* Terminal */

static void terminal_scroll(void)
{
    for (u32 y = 1; y < VGA_HEIGHT; y++)
        for (u32 x = 0; x < VGA_WIDTH; x++)
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] =
                VGA_MEMORY[y * VGA_WIDTH + x];

    for (u32 x = 0; x < VGA_WIDTH; x++)
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
            ' ' | ((u16)color << 8);

    cursor_y = VGA_HEIGHT - 1;
}

static void putchar(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    }
    else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] =
                ' ' | ((u16)color << 8);
        }
    }
    else {
        VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] =
            (u16)c | ((u16)color << 8);

        cursor_x++;

        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= VGA_HEIGHT)
        terminal_scroll();
}

static void print(const char* text)
{
    while (*text)
        putchar(*text++);
}

static void clear_screen(void)
{
    cursor_x = 0;
    cursor_y = 0;

    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        VGA_MEMORY[i] = ' ' | ((u16)COLOR_WHITE << 8);
}

/* String comparison */

static int string_equal(const char* a, const char* b)
{
    while (*a && *b) {
        if (*a != *b)
            return 0;

        a++;
        b++;
    }

    return *a == *b;
}

/* Commands */

static void command_help(void)
{
    print("Available commands:\n");
    print(" help    - Show commands\n");
    print(" clear   - Clear screen\n");
    print(" about   - About potatoOS\n");
    print(" version - Show version\n");
}

static void command_about(void)
{
    print("potatoOS is a hobby operating system.\n");
    print("Built from scratch with C and Assembly.\n");
}

static void command_version(void)
{
    print("potatoOS version 0.1\n");
    print("Architecture: x86 (32-bit)\n");
}

/* Command processor */

static void execute_command(const char* command)
{
    if (string_equal(command, "help"))
        command_help();

    else if (string_equal(command, "clear"))
        clear_screen();

    else if (string_equal(command, "about"))
        command_about();

    else if (string_equal(command, "version"))
        command_version();

    else if (command[0] == 0)
        return;

    else {
        print("Unknown command: ");
        print(command);
        putchar('\n');
        print("Type 'help' for commands.\n");
    }
}

/* Shell */

static void shell(void)
{
    char command[128];
    u32 length = 0;

    print("\npotatoOS> ");

    while (1) {
        if (!keyboard_has_input())
            continue;

        char c = keyboard_getchar();

        if (!c)
            continue;

        if (c == '\n') {
            putchar('\n');
            command[length] = 0;

            execute_command(command);

            length = 0;
            print("\npotatoOS> ");
        }
        else if (c == '\b') {
            if (length > 0) {
                length--;
                putchar('\b');
            }
        }
        else if (length < sizeof(command) - 1) {
            command[length++] = c;
            putchar(c);
        }
    }
}

/* Kernel entry */

void kernel_main(void)
{
    clear_screen();

    color = COLOR_GREEN;
    print("potatoOS v0.1\n");

    color = COLOR_WHITE;
    print("==============================\n");
    print("Welcome to potatoOS!\n");
    print("Kernel initialized.\n");

    color = COLOR_GREEN;
    print("[ OK ] Terminal ready\n");
    print("[ OK ] Keyboard polling ready\n");

    color = COLOR_WHITE;
    print("\nType 'help' to see commands.\n");

    keyboard_init();

    shell();
}
