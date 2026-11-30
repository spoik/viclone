#include "terminal.h"
#include <stdio.h>
#include <unistd.h>

#define MODE_COMMAND 0
#define MODE_REPLACE 1

struct Editor {
    char buffer[100];
    int cursor_position;
    int mode;
    int length;
};

// Returns the mode the should be changed to.
void parse_command(struct Editor *editor, char *character) {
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

// Returns the mode the should be changed to.
void parse_replace(struct Editor *editor, char *character) {
    // Escape
    if (*character == 27) {
        editor->mode = MODE_COMMAND;
        return;
    }
    // Backaspace
    else if (*character == 127) {
        editor->buffer[editor->cursor_position - 1] = ' ';

        if (editor->cursor_position > 0) {
            editor->cursor_position--;
            editor->length--;
        }
    }
    // TODO: Find out why this check isn't preventing characters
    // outside of A-Z from being printed.
    else if (*character >= 65 || *character <= 90) {
        editor->buffer[editor->cursor_position++] = (int)*character;

        if (editor->cursor_position >= editor->length)
            editor->length++;
    }
}

void read_and_render(void) {
    reset_terminal_view();

    char c;
    int cursor_position_length;
    struct Editor editor = {.mode = MODE_COMMAND};

    while (read(STDIN_FILENO, &c, 1) == 1) {
        // ctl + c
        if (c == 3)
            break;

        if (editor.mode == MODE_COMMAND) {
            parse_command(&editor, &c);
        } else {
            parse_replace(&editor, &c);
        }

        // position cursor
        cursor_position_length =
            sprintf(editor.buffer + editor.length, "\x1b[%dG",
                    editor.cursor_position + 1);

        reset_terminal_view();
        write(STDIN_FILENO, &editor.buffer,
              editor.length + cursor_position_length);
    }
}

int main(void) {
    config_terminal();

    read_and_render();

    reset_terminal();

    return 0;
}
