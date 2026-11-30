#include "terminal.h"
#include <stdio.h>
#include <unistd.h>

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

void read_and_render(void) {
    reset_terminal_view();

    char character;
    struct Editor editor = {.mode = MODE_COMMAND};

    while (read(STDIN_FILENO, &character, 1) == 1) {
        // ctl + c
        if (character == 3)
            break;

        editor_parse_input(&editor, &character);

        reset_terminal_view();
        editor_write_buffer(&editor);
    }
}

int main(void) {
    config_terminal();
    read_and_render();
    reset_terminal();

    return 0;
}
