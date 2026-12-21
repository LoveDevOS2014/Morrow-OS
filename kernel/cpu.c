#include "morrow/cpu.h"

#include <stdint.h>

#include "morrow/console.h"

static void cpuid(uint32_t leaf, uint32_t *a, uint32_t *b,
                  uint32_t *c, uint32_t *d)
{
    __asm__ volatile ("cpuid"
                      : "=a"(*a), "=b"(*b), "=c"(*c), "=d"(*d)
                      : "a"(leaf), "c"(0));
}

void cpu_print_info(void)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    char vendor[13];

    cpuid(0, &eax, &ebx, &ecx, &edx);
    vendor[0] = (char)(ebx & 0xff);
    vendor[1] = (char)((ebx >> 8) & 0xff);
    vendor[2] = (char)((ebx >> 16) & 0xff);
    vendor[3] = (char)((ebx >> 24) & 0xff);
    vendor[4] = (char)(edx & 0xff);
    vendor[5] = (char)((edx >> 8) & 0xff);
    vendor[6] = (char)((edx >> 16) & 0xff);
    vendor[7] = (char)((edx >> 24) & 0xff);
    vendor[8] = (char)(ecx & 0xff);
    vendor[9] = (char)((ecx >> 8) & 0xff);
    vendor[10] = (char)((ecx >> 16) & 0xff);
    vendor[11] = (char)((ecx >> 24) & 0xff);
    vendor[12] = '\0';

    console_write("Architecture: x86_64 (Limine entered long mode)\nCPU vendor: ");
    console_write(vendor);
    console_write("\nMaximum basic CPUID leaf: ");
    console_write_u64(eax);
    console_write("\n");
}

void cpu_halt(void)
{
    __asm__ volatile ("cli");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
