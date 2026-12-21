#include "morrow/console.h"

#include <stdbool.h>

#include "morrow/serial.h"

void console_init(void)
{
    serial_init();
}

void console_putc(char character)
{
    if (character == '\n') {
        serial_write_char('\r');
    }
    serial_write_char(character);
}

void console_write_n(const char *text, size_t length)
{
    if (text == 0) {
        return;
    }
    for (size_t i = 0; i < length; ++i) {
        console_putc(text[i]);
    }
}

void console_write(const char *text)
{
    if (text == 0) {
        return;
    }
    while (*text != '\0') {
        console_putc(*text++);
    }
}

void console_write_u64(uint64_t value)
{
    char digits[20];
    size_t count = 0;

    do {
        digits[count++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value != 0 && count < sizeof(digits));

    while (count != 0) {
        console_putc(digits[--count]);
    }
}

void console_write_hex(uint64_t value)
{
    static const char digits[] = "0123456789abcdef";
    bool started = false;
    console_write("0x");
    for (int shift = 60; shift >= 0; shift -= 4) {
        const uint8_t nibble = (uint8_t)((value >> shift) & 0xf);
        if (nibble != 0 || started || shift == 0) {
            console_putc(digits[nibble]);
            started = true;
        }
    }
}

void console_set_amber(void)
{
    console_write("\033[38;5;172m");
}

void console_set_default(void)
{
    console_write("\033[38;5;7m");
}

void console_clear(void)
{
    console_write("\033[2J\033[H");
}

size_t console_readline(char *buffer, size_t capacity)
{
    if (buffer == 0 || capacity < 2) {
        return 0;
    }

    size_t length = 0;
    buffer[0] = '\0';
    for (;;) {
        char character;
        if (!serial_try_read_char(&character)) {
            __asm__ volatile ("pause");
            continue;
        }

        if (character == '\r' || character == '\n') {
            console_write("\n");
            buffer[length] = '\0';
            return length;
        }
        if (character == '\b' || character == 0x7f) {
            if (length != 0) {
                --length;
                console_write("\b \b");
            }
            continue;
        }
        if ((unsigned char)character < 0x20 || (unsigned char)character > 0x7e) {
            continue;
        }
        if (length + 1 >= capacity) {
            console_putc('\a');
            continue;
        }
        buffer[length++] = character;
        buffer[length] = '\0';
        console_putc(character);
    }
}
