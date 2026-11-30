#include "editor.h"
#include <stdio.h>
#include <unistd.h>

void editor_command(struct Editor *editor, char *character) {
    switch (*character) {
        case 'i':
            editor->mode = MODE_REPLACE;
            return;
        case 'h':
            editor->cursor_position--;
            break;
        case 'l':
            editor->cursor_position++;
            break;
    }
}

void editor_replace(struct Editor *editor, char *character) {
    // Escape
    if (*character == 27) {
        editor->mode = MODE_COMMAND;
        editor->cursor_position--;
        return;
    }

    struct Buffer *buffer = &editor->buffer;

    // Backaspace
    if (*character == 127) {
        if (editor->cursor_position == 0)
            return;

        buffer->contents[editor->cursor_position - 1] = ' ';

        editor->cursor_position--;
        buffer->length--;
    }
    // TODO: Find out why this check isn't preventing characters
    // outside of A-Z from being printed.
    else if (*character >= 65 || *character <= 90) {
        buffer->contents[editor->cursor_position++] = (int)*character;

        if (editor->cursor_position >= buffer->length)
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
                editor->cursor_position + 1);

    write(STDIN_FILENO, buffer, buffer->length + cursor_position_length);
}
