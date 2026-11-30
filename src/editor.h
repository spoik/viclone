#ifndef EDITOR_H
#define EDITOR_H

#define MODE_COMMAND 0
#define MODE_REPLACE 1

struct Buffer {
    char contents[100];
    int length;
};

struct Editor {
    struct Buffer buffer;
    int cursor_position;
    int mode;
};

void editor_command(struct Editor *editor, char *character);
void editor_replace(struct Editor *editor, char *character);
void editor_parse_input(struct Editor *editor, char *character);
void editor_write_buffer(struct Editor *editor);

#endif // !EDITOR_H
