
/*
 * potatoOS Kernel
 * Version 0.1
 */

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

#define VGA_MEMORY ((volatile u16*)0xB8000)
#define VGA_WIDTH  80
#define VGA_HEIGHT 25

#define COLOR_WHITE 0x0F
#define COLOR_GREEN 0x0A
#define COLOR_RED   0x0C

static u32 cursor_x = 0;
static u32 cursor_y = 0;
static u8 current_color = COLOR_WHITE;

static void terminal_clear(void)
{
    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        VGA_MEMORY[i] = (u16)' ' | ((u16)current_color << 8);

    cursor_x = 0;
    cursor_y = 0;
}

static void terminal_scroll(void)
{
    for (u32 y = 1; y < VGA_HEIGHT; y++)
        for (u32 x = 0; x < VGA_WIDTH; x++)
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] =
                VGA_MEMORY[y * VGA_WIDTH + x];

    for (u32 x = 0; x < VGA_WIDTH; x++)
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
            (u16)' ' | ((u16)current_color << 8);

    cursor_y = VGA_HEIGHT - 1;
}

static void terminal_putchar(char c)
{
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else {
        VGA_MEMORY[cursor_y * VGA_WIDTH + cursor_x] =
            (u16)c | ((u16)current_color << 8);

        cursor_x++;

        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= VGA_HEIGHT)
        terminal_scroll();
}

static void terminal_write(const char* str)
{
    while (*str)
        terminal_putchar(*str++);
}

static void terminal_set_color(u8 color)
{
    current_color = color;
}

void kernel_main(void)
{
    terminal_clear();

    terminal_set_color(COLOR_GREEN);
    terminal_write("potatoOS v0.1\n");

    terminal_set_color(COLOR_WHITE);
    terminal_write("==============================\n");
    terminal_write("Custom operating system\n");
    terminal_write("Kernel initialized!\n\n");

    terminal_set_color(COLOR_GREEN);
    terminal_write("[ OK ] VGA terminal ready\n");

    terminal_set_color(COLOR_WHITE);
    terminal_write("[ OK ] Kernel running\n");
    terminal_write("[ .. ] Memory manager: pending\n");
    terminal_write("[ .. ] Keyboard driver: pending\n");
    terminal_write("[ .. ] Filesystem: pending\n\n");

    terminal_set_color(COLOR_RED);
    terminal_write("potatoOS is under development!\n");

    terminal_set_color(COLOR_WHITE);

    for (;;)
        __asm__ volatile ("hlt");
}

