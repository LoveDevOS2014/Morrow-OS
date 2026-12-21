#include <stdbool.h>
#include <stdint.h>

#include "morrow/console.h"
#include "morrow/cpu.h"
#include "morrow/interrupts.h"
#include "morrow/limine.h"
#include "morrow/memory.h"
#include "morrow/panic.h"
#include "morrow/shell.h"

#define REQUEST __attribute__((used, section(".limine_requests"), aligned(8)))

REQUEST LIMINE_REQUESTS_START_MARKER;
REQUEST LIMINE_BASE_REVISION_3;

REQUEST struct limine_hhdm_request hhdm_request = {
    .id = { LIMINE_COMMON_MAGIC_1, LIMINE_COMMON_MAGIC_2,
            0x48dcf1cb8ad2b852, 0x63984e959a98244b },
    .revision = 0,
    .response = 0
};

REQUEST struct limine_memmap_request memmap_request = {
    .id = { LIMINE_COMMON_MAGIC_1, LIMINE_COMMON_MAGIC_2,
            0x67cf3d9d378a806f, 0xe304acdfc50c3c62 },
    .revision = 0,
    .response = 0
};

REQUEST struct limine_bootloader_info_request bootloader_request = {
    .id = { LIMINE_COMMON_MAGIC_1, LIMINE_COMMON_MAGIC_2,
            0xf55038d8e2a1202f, 0x279426fcf5f59740 },
    .revision = 0,
    .response = 0
};

REQUEST LIMINE_REQUESTS_END_MARKER;

static void log_stage(const char *stage)
{
    console_set_amber();
    console_write("[ok] ");
    console_set_default();
    console_write(stage);
    console_write("\n");
}

void kernel_main(void)
{
    console_init();
    console_set_default();
    console_write("\nMorrowOS 0.1 — First Light\n");
    console_write("A computer, without the extra noise.\n\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED) {
        panic("Limine did not support the requested protocol base revision 3");
    }
    if (memmap_request.response == 0 || hhdm_request.response == 0) {
        panic("Limine did not provide the required memory map or direct map");
    }
    log_stage("Limine handoff validated");

    if (bootloader_request.response != 0 &&
        bootloader_request.response->name != 0 &&
        bootloader_request.response->version != 0) {
        console_write("Bootloader: ");
        console_write(bootloader_request.response->name);
        console_write(" ");
        console_write(bootloader_request.response->version);
        console_write("\n");
    }

    cpu_print_info();
    log_stage("CPUID inspected");

    if (!memory_init(memmap_request.response, hhdm_request.response->offset)) {
        panic("Limine memory-map response failed validation");
    }
    log_stage("Memory map inspected; bounded PMM bitmap initialized");
    memory_print_info();

    idt_init();
    log_stage("IDT loaded; hardware interrupts remain disabled");
    console_write("Input: polled COM1 serial. Timer: unavailable.\n\n");
    log_stage("Morrow Shell ready");
    shell_run();
}
