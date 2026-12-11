#include "editor.h"
#include "buffer.h"
#include <stdio.h>
#include <unistd.h>

int editor_init(struct Editor *editor) { return buffer_init(&editor->buffer); }
void editor_deinit(struct Editor *editor) { buffer_deinit(&editor->buffer); }

// Returns the row the cursor is currently in.
struct Row *editor_cursor_row(struct Editor *editor) {
    return &editor->buffer.rows[editor->cursor_position.row];
}

static void editor_command(struct Editor *editor, char *character) {
    switch (*character) {
        case 'i':
            editor->mode = MODE_REPLACE;
            return;
        case 'h':
            if (editor->cursor_position.column == 0)
                break;

            editor->cursor_position.column--;
            break;
        case 'l':
            if (editor->cursor_position.column ==
                editor_cursor_row(editor)->length - 1)
                break;

            editor->cursor_position.column++;
            break;
        case 'j':
            if (editor->cursor_position.row == editor->buffer.row_length)
                break;

            editor->cursor_position.row++;
            break;
        case 'k':
            if (editor->cursor_position.row == 0)
                break;

            editor->cursor_position.row--;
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
    struct Row *row = editor_cursor_row(editor);

    // Backaspace
    if (*character == 127) {
        if (editor->cursor_position.column == 0)
            return;

        row->contents[cursor_position->column - 1] = ' ';

        cursor_position->column--;
        row->length--;
    } else if (*character == '\n') {
        cursor_position->column = 0;
        cursor_position->row++;

        buffer->row_length++;

        return;
    }
    // TODO: Find out why this check isn't preventing characters
    // outside of A-Z from being printed.
    else if (*character >= 65 || *character <= 90) {
        row->contents[cursor_position->column++] = *character;

        if (cursor_position->column >= row->length)
            row->length++;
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

    // Measure the total size of an output string needed.
    //
    // Start at one to account for the ending null character.
    int output_length = 1;

    for (int i = 0; i <= buffer->row_length; i++) {
        // + 1 for the newline output for each row.
        output_length += buffer->rows[i].length + 1;
    }

    // Build the output string.
    char output[output_length];

    int output_position = 0;

    for (int i = 0; i <= buffer->row_length; i++) {
        struct Row *row = &buffer->rows[i];

        for (int j = 0; j < row->length; j++) {
            output[output_position] = row->contents[j];
            output_position++;
        }

        if (i < buffer->row_length) {
            output[output_position] = '\n';
            output_position++;
        }
    }

    output[output_position] = '\0';
    output_position++;

    struct CusorPosition *cursor_position = &editor->cursor_position;

    // position cursor
    int cursor_position_length =
        sprintf(output + output_position, "\x1b[%d;%dH",
                cursor_position->row + 1, cursor_position->column + 1);

    // Write the output.
    write(STDIN_FILENO, output, output_position + cursor_position_length);
}
