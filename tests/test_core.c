#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "morrow/console.h"
#include "morrow/memory.h"
#include "morrow/shell.h"

void console_write(const char *text)
{
    (void)text;
}

void console_write_u64(uint64_t value)
{
    (void)value;
}

static void test_shell_parser(void)
{
    char command[SHELL_COMMAND_CAPACITY];
    char arguments[SHELL_INPUT_CAPACITY];
    static const char too_long_command[] = "this-command-name-is-far-too-long";

    assert(shell_parse("  echo  hello world  ", 21, command, sizeof(command),
                       arguments, sizeof(arguments)));
    assert(strcmp(command, "echo") == 0);
    assert(strcmp(arguments, "hello world") == 0);

    assert(shell_parse(" \t ", 3, command, sizeof(command),
                       arguments, sizeof(arguments)));
    assert(command[0] == '\0' && arguments[0] == '\0');

    assert(shell_parse("version", 7, command, sizeof(command),
                       arguments, sizeof(arguments)));
    assert(strcmp(command, "version") == 0 && arguments[0] == '\0');

    assert(!shell_parse(too_long_command, sizeof(too_long_command) - 1,
                        command, sizeof(command), arguments, sizeof(arguments)));
    assert(command[0] == '\0');
    assert(!shell_parse("echo 123456", 11, command, sizeof(command),
                        arguments, 4));
    assert(command[0] == '\0');
    assert(!shell_parse("echo", SHELL_INPUT_CAPACITY, command,
                        sizeof(command), arguments, sizeof(arguments)));
}

static void test_memory_ranges(void)
{
    uint64_t first;
    uint64_t count;

    assert(memory_range_to_pages(0x1001, 0x2fff, &first, &count));
    assert(first == 2 && count == 2);

    assert(memory_range_to_pages(0x2000, 0x2000, &first, &count));
    assert(first == 2 && count == 2);

    assert(!memory_range_to_pages(0x1001, 0x0ffe, &first, &count));
    assert(!memory_range_to_pages(UINT64_MAX - 7, 16, &first, &count));
    assert(!memory_range_to_pages(0, 4096, NULL, &count));
}

static void test_memory_map_and_allocator(void)
{
    struct limine_memmap_entry usable = {
        .base = 0x1000, .length = 3 * MEMORY_PAGE_SIZE,
        .type = LIMINE_MEMMAP_USABLE
    };
    struct limine_memmap_entry reserved = {
        .base = 0x4000, .length = MEMORY_PAGE_SIZE,
        .type = LIMINE_MEMMAP_RESERVED
    };
    struct limine_memmap_entry *entries[] = { &usable, &reserved };
    struct limine_memmap_response response = {
        .entry_count = 2, .entries = entries
    };
    struct memory_statistics statistics;

    assert(memory_init(&response, 0x10000000));
    memory_get_statistics(&statistics);
    assert(statistics.map_entries == 2 && statistics.free_pages == 3);
    assert((uintptr_t)memory_allocate_page() == 0x10001000);
    assert((uintptr_t)memory_allocate_page() == 0x10002000);
    assert((uintptr_t)memory_allocate_page() == 0x10003000);
    assert(memory_allocate_page() == NULL);
    memory_get_statistics(&statistics);
    assert(statistics.free_pages == 0 && statistics.allocated_pages == 3);

    struct limine_memmap_entry *invalid_entries[] = { NULL };
    response.entry_count = 1;
    response.entries = invalid_entries;
    assert(!memory_init(&response, 0x10000000));
}

int main(void)
{
    test_shell_parser();
    test_memory_ranges();
    test_memory_map_and_allocator();
    puts("host tests: parser, memory-map, range, and allocator checks passed");
    return 0;
}
