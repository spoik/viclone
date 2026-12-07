#ifndef EDITOR_H
#define EDITOR_H

#define MODE_COMMAND 0
#define MODE_REPLACE 1

struct CusorPosition {
    int row;
    int column;
};

struct Row {
    int length;
    char contents[100];
};

struct Buffer {
    int row_length;
    struct Row rows[100];
};

struct Editor {
    int mode;
    struct CusorPosition cursor_position;
    struct Buffer buffer;
};

struct Row *editor_cursor_row(struct Editor *editor);
void editor_parse_input(struct Editor *editor, char *character);
void editor_write_buffer(struct Editor *editor);

#endif // !EDITOR_H
