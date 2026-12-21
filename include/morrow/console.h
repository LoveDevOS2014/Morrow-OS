#ifndef MORROW_CONSOLE_H
#define MORROW_CONSOLE_H

#include <stddef.h>
#include <stdint.h>

void console_init(void);
void console_write(const char *text);
void console_write_n(const char *text, size_t length);
void console_putc(char character);
void console_write_u64(uint64_t value);
void console_write_hex(uint64_t value);
void console_set_amber(void);
void console_set_default(void);
void console_clear(void);
size_t console_readline(char *buffer, size_t capacity);

#endif
