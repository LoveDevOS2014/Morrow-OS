#include <stdbool.h>
#include <stdint.h>

#include "morrow/console.h"
#include "morrow/cpu.h"

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

bool arch_reboot(void)
{
    for (uint32_t wait = 0; wait < 1000000; ++wait) {
        if ((inb(0x64) & 0x02) == 0) {
            outb(0x64, 0xfe);
            for (volatile uint32_t delay = 0; delay < 1000000; ++delay) {
                __asm__ volatile ("pause");
            }
            return false;
        }
    }
    return false;
}

void reboot_command(void)
{
    console_write("Requesting reboot via the legacy 8042 controller...");
    if (!arch_reboot()) {
        console_write("\nThe controller did not reset the VM; returning to the shell.\n");
    }
}
