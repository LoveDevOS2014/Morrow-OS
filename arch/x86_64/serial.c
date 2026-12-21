#include "morrow/serial.h"

#include <stdint.h>

#define COM1 0x3f8

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serial_init(void)
{
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xc7);
    outb(COM1 + 4, 0x0b);
}

void serial_write_char(char character)
{
    for (uint32_t wait = 0; wait < 1000000; ++wait) {
        if ((inb(COM1 + 5) & 0x20) != 0) {
            outb(COM1, (uint8_t)character);
            return;
        }
    }
}

bool serial_try_read_char(char *character)
{
    if (character == 0 || (inb(COM1 + 5) & 0x01) == 0) {
        return false;
    }
    *character = (char)inb(COM1);
    return true;
}
