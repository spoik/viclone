#include "editor.h"
#include <stdio.h>
#include <unistd.h>

static void editor_command(struct Editor *editor, char *character) {
    switch (*character) {
        case 'i':
            editor->mode = MODE_REPLACE;
            return;
        case 'h':
            editor->cursor_position.column--;
            break;
        case 'l':
            editor->cursor_position.column++;
            break;
    }
}

static void editor_replace(struct Editor *editor, char *character) {
    // Escape
    if (*character == 27) {
        editor->mode = MODE_COMMAND;
        editor->cursor_position.column--;
        return;
    }

    struct Buffer *buffer = &editor->buffer;
    struct CusorPosition *cursor_position = &editor->cursor_position;

    // Backaspace
    if (*character == 127) {
        if (editor->cursor_position.column == 0)
            return;

        buffer->contents[cursor_position->column - 1] = ' ';

        cursor_position->column--;
        buffer->length--;
    }
    // TODO: Find out why this check isn't preventing characters
    // outside of A-Z from being printed.
    else if (*character >= 65 || *character <= 90) {
        buffer->contents[cursor_position->column++] = (int)*character;

        if (cursor_position->column >= buffer->length)
            buffer->length++;
    }
}

void editor_parse_input(struct Editor *editor, char *character) {
    if (editor->mode == MODE_COMMAND) {
        editor_command(editor, character);
    } else {
        editor_replace(editor, character);
    }
}

void editor_write_buffer(struct Editor *editor) {
    struct Buffer *buffer = &editor->buffer;

    // position cursor
    int cursor_position_length =
        sprintf(buffer->contents + buffer->length, "\x1b[%dG",
                editor->cursor_position.column + 1);

    write(STDIN_FILENO, buffer->contents, buffer->length + cursor_position_length);
}
