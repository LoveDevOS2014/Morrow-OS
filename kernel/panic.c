#include "morrow/panic.h"

#include "morrow/console.h"
#include "morrow/cpu.h"

void panic(const char *reason)
{
    console_set_amber();
    console_write("\n*** MORROWOS KERNEL PANIC ***\n");
    console_set_default();
    console_write("Reason: ");
    console_write(reason != 0 ? reason : "unspecified");
    console_write("\nThe machine has halted.\n");
    cpu_halt();
}
