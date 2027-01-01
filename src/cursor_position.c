#include "cursor_position.h"
#include <stdio.h>

const char CURSOR_POSITION_TEMPLATE[] = "\x1b[%d;%dH";

int cursor_position_write(const struct CusorPosition *cursor_position,
                          char *buffer, int max_length) {
    return snprintf(buffer, max_length, CURSOR_POSITION_TEMPLATE,
                    cursor_position->row + 1, cursor_position->column + 1);
}
