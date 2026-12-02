#include <stddef.h>
#include <stdint.h>
#include "keyboard.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t*)0xB8000)
#define COLOR 0x0F

static size_t cursor_x = 0;
static size_t cursor_y = 0;
static const char prompt[] = "potatoOS> ";

static void clear_screen(void) {
    for (size_t y = 0; y < VGA_HEIGHT; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            VGA_MEMORY[y * VGA_WIDTH + x] = ((uint16_t)COLOR << 8) | ' ';
    cursor_x = 0;
    cursor_y = 0;
}

static void scroll_if_needed(void) {
    if (cursor_y < VGA_HEIGHT) return;
    for (size_t y = 1; y < VGA_HEIGHT; y++)
        for (size_t x = 0; x < VGA_WIDTH; x++)
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] = VGA_MEMORY[y * VGA_WIDTH + x];
    for (size_t x = 0; x < VGA_WIDTH; x++)
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = ((uint16_t)COLOR << 8) | ' ';
    cursor_y = VGA_HEIGHT - 1;
}

static void putchar_terminal(char c) {
    if (c == '\n') { cursor_x = 0; cursor_y++; }
    else if (c == '\r') { cursor_x = 0; }
    else if (c == '\b') {
        if (cursor_x > 0) cursor_x--;
        else if (cursor_y > 0) { cursor_y--; cursor_x = VGA_WIDTH - 1; }
        VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] = ((uint16_t)COLOR << 8) | ' ';
    } else {
        VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] = ((uint16_t)COLOR << 8) | (uint8_t)c;
        cursor_x++;
        if (cursor_x >= VGA_WIDTH) { cursor_x = 0; cursor_y++; }
    }
    scroll_if_needed();
}

static void print(const char *s) {
    while (*s) putchar_terminal(*s++);
}

static int streq(const char *a, const char *b) {
    while (*a && *b && *a == *b) { a++; b++; }
    return *a == *b;
}

static void run_command(const char *cmd) {
    if (streq(cmd, "help")) {
        print("Commands: help, clear, about, version\n");
    } else if (streq(cmd, "clear")) {
        clear_screen();
    } else if (streq(cmd, "about")) {
        print("potatoOS is a tiny hobby operating system.\n");
    } else if (streq(cmd, "version")) {
        print("potatoOS 0.1-dev (x86, 32-bit)\n");
    } else if (cmd[0] == '\0') {
        /* empty command */
    } else {
        print("Unknown command. Type help.\n");
    }
}

void kernel_main(void) {
    char input[128];
    size_t length = 0;

    keyboard_init();
    clear_screen();
    print("potatoOS v0.1-dev\n");
    print("Tiny x86 hobby kernel. Type help.\n\n");
    print(prompt);

    for (;;) {
        if (!keyboard_has_input()) continue;
        char c = keyboard_getchar();
        if (c == 0 || c == '\t') continue;
        if (c == '\n') {
            putchar_terminal('\n');
            input[length] = '\0';
            run_command(input);
            length = 0;
            print(prompt);
        } else if (c == '\b') {
            if (length > 0) {
                length--;
                putchar_terminal('\b');
            }
        } else if (c >= 32 && c <= 126 && length < sizeof(input) - 1) {
            input[length++] = c;
            putchar_terminal(c);
        }
    }
}
