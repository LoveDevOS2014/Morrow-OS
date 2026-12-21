#include "morrow/shell.h"

static bool is_space(char character)
{
    return character == ' ' || character == '\t';
}

static void clear_buffer(char *buffer, size_t capacity)
{
    if (buffer != 0 && capacity != 0) {
        buffer[0] = '\0';
    }
}

bool shell_parse(const char *input, size_t length,
                 char *command, size_t command_capacity,
                 char *arguments, size_t arguments_capacity)
{
    clear_buffer(command, command_capacity);
    clear_buffer(arguments, arguments_capacity);
    if (input == 0 || command == 0 || arguments == 0 ||
        command_capacity == 0 || arguments_capacity == 0 ||
        length >= SHELL_INPUT_CAPACITY) {
        return false;
    }

    size_t start = 0;
    while (start < length && is_space(input[start])) {
        ++start;
    }
    if (start == length) {
        return true;
    }

    size_t end = start;
    while (end < length && !is_space(input[end])) {
        ++end;
    }
    const size_t command_length = end - start;
    if (command_length >= command_capacity) {
        return false;
    }
    for (size_t i = 0; i < command_length; ++i) {
        command[i] = input[start + i];
    }
    command[command_length] = '\0';

    while (end < length && is_space(input[end])) {
        ++end;
    }
    size_t argument_end = length;
    while (argument_end > end && is_space(input[argument_end - 1])) {
        --argument_end;
    }
    const size_t argument_length = argument_end - end;
    if (argument_length >= arguments_capacity) {
        clear_buffer(command, command_capacity);
        return false;
    }
    for (size_t i = 0; i < argument_length; ++i) {
        arguments[i] = input[end + i];
    }
    arguments[argument_length] = '\0';
    return true;
}
