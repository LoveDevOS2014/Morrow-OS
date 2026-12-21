#include "morrow/shell.h"

#include <stdbool.h>

#include "morrow/console.h"
#include "morrow/cpu.h"
#include "morrow/memory.h"
#include "morrow/panic.h"

extern void reboot_command(void);

static void print_help(void)
{
    console_write("help        List commands\n"
                  "about       Show MorrowOS identity\n"
                  "version     Show release and build identity\n"
                  "clear       Clear the serial terminal\n"
                  "echo TEXT   Print TEXT\n"
                  "cpuinfo     Show CPUID information\n"
                  "meminfo     Show memory-map and allocator statistics\n"
                  "uptime      Explain timer availability\n"
                  "reboot      Request reset through the legacy 8042 controller\n"
                  "panic-test  Deliberately halt this VM after a warning\n");
}

static void print_about(void)
{
    console_write("MorrowOS — A computer, without the extra noise.\n"
                  "A small, inspectable, experimental x86_64 computer environment.\n");
}

static void print_version(void)
{
    console_write("MorrowOS 0.1 — First Light\nBuild: 0.1.0 (source release)\n");
}

static bool strings_equal(const char *left, const char *right)
{
    size_t i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        if (left[i] != right[i]) {
            return false;
        }
        ++i;
    }
    return left[i] == right[i];
}

static void execute_command(const char *command, const char *arguments)
{
    if (command[0] == '\0') {
        return;
    }
    if (strings_equal(command, "help")) {
        print_help();
    } else if (strings_equal(command, "about")) {
        print_about();
    } else if (strings_equal(command, "version")) {
        print_version();
    } else if (strings_equal(command, "clear")) {
        console_clear();
    } else if (strings_equal(command, "echo")) {
        console_write(arguments);
        console_write("\n");
    } else if (strings_equal(command, "cpuinfo")) {
        cpu_print_info();
    } else if (strings_equal(command, "meminfo")) {
        memory_print_info();
    } else if (strings_equal(command, "uptime")) {
        console_write("Uptime unavailable: no timer source is initialized.\n");
    } else if (strings_equal(command, "reboot")) {
        reboot_command();
    } else if (strings_equal(command, "panic-test")) {
        console_write("WARNING: panic-test will halt this VM; it will not reboot it.\n");
        panic("deliberate panic-test requested from Morrow Shell");
    } else {
        console_write("Unknown command: ");
        console_write(command);
        console_write(". Type 'help' to list implemented commands.\n");
    }
}

void shell_run(void)
{
    char line[SHELL_INPUT_CAPACITY];
    char command[SHELL_COMMAND_CAPACITY];
    char arguments[SHELL_INPUT_CAPACITY];

    for (;;) {
        console_set_amber();
        console_write("morrow> ");
        console_set_default();
        const size_t length = console_readline(line, sizeof(line));
        if (!shell_parse(line, length, command, sizeof(command),
                         arguments, sizeof(arguments))) {
            console_write("Input could not be parsed safely.\n");
            continue;
        }
        execute_command(command, arguments);
    }
}
