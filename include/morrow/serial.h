#ifndef MORROW_SERIAL_H
#define MORROW_SERIAL_H

#include <stdbool.h>

void serial_init(void);
void serial_write_char(char character);
bool serial_try_read_char(char *character);

#endif
