#include "editor/cursor_commands.h"

void editor_move_cursor_right(struct Editor *editor) {
    if (editor->cursor_position.column >=
        editor_cursor_row(editor)->length - 1)
        return;

    editor->cursor_position.column++;
}

void editor_move_cursor_left(struct Editor *editor) {
    if (editor->cursor_position.column == 0)
        return;

    editor->cursor_position.column--;
}

void editor_move_cursor_down(struct Editor *editor) {
    if (editor->cursor_position.row + 1 == editor->buffer.row_length)
        return;

    editor->cursor_position.row++;
}

void editor_move_cursor_up(struct Editor *editor) {
    if (editor->cursor_position.row == 0)
        return;

    editor->cursor_position.row--;
}
