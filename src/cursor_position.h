#ifndef CUSOR_POSITION_H
#define CUSOR_POSITION_H

struct CusorPosition {
    int row;
    int column;
};

int cursor_position_write(const struct CusorPosition *cursor_position,
                          char *buffer, int max_length);
#endif
