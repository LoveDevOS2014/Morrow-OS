#include "morrow/interrupts.h"

#include <stdint.h>

#include "morrow/console.h"
#include "morrow/cpu.h"

struct idt_gate {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t attributes;
    uint16_t offset_middle;
    uint32_t offset_high;
    uint32_t reserved;
} __attribute__((packed));

struct idt_pointer {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

static struct idt_gate idt[256] __attribute__((aligned(16)));

static void fail_stop_gate(void)
{
    console_write("\n[MorrowOS] Unhandled exception or interrupt; CPU halted.\n");
    cpu_halt();
}

static void set_gate(uint8_t vector, uint64_t handler, uint16_t selector)
{
    idt[vector].offset_low = (uint16_t)handler;
    idt[vector].selector = selector;
    idt[vector].ist = 0;
    idt[vector].attributes = 0x8e;
    idt[vector].offset_middle = (uint16_t)(handler >> 16);
    idt[vector].offset_high = (uint32_t)(handler >> 32);
    idt[vector].reserved = 0;
}

void idt_init(void)
{
    uint16_t selector;
    __asm__ volatile ("mov %%cs, %0" : "=r"(selector));
    for (uint16_t vector = 0; vector < 256; ++vector) {
        set_gate((uint8_t)vector, (uint64_t)(uintptr_t)fail_stop_gate, selector);
    }

    const struct idt_pointer pointer = {
        .limit = (uint16_t)(sizeof(idt) - 1),
        .base = (uint64_t)(uintptr_t)idt
    };
    __asm__ volatile ("lidt %0" : : "m"(pointer));
}
