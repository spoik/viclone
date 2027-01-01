#ifndef EDITOR_H
#define EDITOR_H

#include "buffer.h"

#define MODE_COMMAND 0
#define MODE_REPLACE 1

struct CusorPosition {
    int row;
    int column;
};

struct Editor {
    int mode;
    struct CusorPosition cursor_position;
    struct Buffer buffer;
};

int editor_init(struct Editor *editor);
void editor_deinit(struct Editor *editor);

struct Row *editor_cursor_row(struct Editor *editor);
void editor_parse_input(struct Editor *editor, char character);
int editor_write_buffer(const struct Editor *editor, int fd);

#endif // !EDITOR_H
