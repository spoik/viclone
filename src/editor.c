#include "editor.h"
#include "buffer.h"
#include <stdio.h>
#include <unistd.h>

const char CURSOR_POSITION_TEMPLATE[] = "\x1b[%d;%dH";

int editor_init(struct Editor *editor) { return buffer_init(&editor->buffer); }
void editor_deinit(struct Editor *editor) { buffer_deinit(&editor->buffer); }

// Returns the row the cursor is currently in.
struct Row *editor_cursor_row(struct Editor *editor) {
    return &editor->buffer.rows[editor->cursor_position.row];
}

static void editor_command(struct Editor *editor, char character) {
    struct CusorPosition *cursor_position = &editor->cursor_position;

    switch (character) {
        case 'i':
            editor->mode = MODE_REPLACE;
            return;
        case 'h':
            if (cursor_position->column == 0)
                break;

            cursor_position->column--;
            break;
        case 'l':
            if (cursor_position->column >=
                editor_cursor_row(editor)->length - 1)
                break;

            cursor_position->column++;
            break;
        case 'j':
            if (cursor_position->row + 1 == editor->buffer.row_length)
                break;

            cursor_position->row++;
            break;
        case 'k':
            if (cursor_position->row == 0)
                break;

            cursor_position->row--;
            break;
    }
}

static void editor_replace(struct Editor *editor, char character) {
    // Escape
    if (character == 27) {
        editor->mode = MODE_COMMAND;
        editor->cursor_position.column--;
        return;
    }

    struct Buffer *buffer = &editor->buffer;
    struct CusorPosition *cursor_position = &editor->cursor_position;
    struct Row *row = editor_cursor_row(editor);

    // Backaspace
    if (character == 127) {
        if (editor->cursor_position.column == 0)
            return;

        row->contents[cursor_position->column - 1] = ' ';

        cursor_position->column--;
        row->length--;
    } else if (character == '\n') {
        cursor_position->column = 0;
        cursor_position->row++;

        buffer->row_length++;

        return;
    }
    // TODO: Find out why this check isn't preventing characters
    // outside of A-Z from being printed.
    else if (character >= 65 || character <= 90) {
        row->contents[cursor_position->column++] = character;

        if (cursor_position->column >= row->length)
            row->length++;
    }
}

void editor_parse_input(struct Editor *editor, char character) {
    if (editor->mode == MODE_COMMAND) {
        editor_command(editor, character);
    } else {
        editor_replace(editor, character);
    }
}

int cursor_position_write(const struct CusorPosition *cursor_position, char *buffer,
                          int max_length) {
    return snprintf(buffer, max_length, CURSOR_POSITION_TEMPLATE,
                    cursor_position->row + 1, cursor_position->column + 1);
}

int editor_write_buffer(const struct Editor *editor, int fd) {
    const struct Buffer *buffer = &editor->buffer;
    const struct CusorPosition *cursor_position = &editor->cursor_position;

    int output_length = buffer_rows_total_length(&editor->buffer);

    // Add one to account for the ending null character.
    output_length += 1;

    // TODO: Check return for errors.
    int cursor_position_length =
        cursor_position_write(cursor_position, NULL, 0);

    output_length += cursor_position_length;

    // Build the output string.
    char output[output_length];

    int output_position = 0;

    for (int i = 0; i <= buffer->row_length; i++) {
        const struct Row *row = &buffer->rows[i];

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

    // position the cursor
    // TODO: Check return for errors.
    cursor_position_write(cursor_position, output + output_position,
                          output_length);
    int size_to_write = output_position + cursor_position_length;

    // Write the output.
    write(fd, output, size_to_write);

    return size_to_write;
}
