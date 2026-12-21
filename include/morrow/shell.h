#ifndef MORROW_SHELL_H
#define MORROW_SHELL_H

#include <stdbool.h>
#include <stddef.h>

#define SHELL_INPUT_CAPACITY 128
#define SHELL_COMMAND_CAPACITY 32

bool shell_parse(const char *input, size_t length,
                 char *command, size_t command_capacity,
                 char *arguments, size_t arguments_capacity);
void shell_run(void) __attribute__((noreturn));

#endif
