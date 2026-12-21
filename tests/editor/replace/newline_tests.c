#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_replace, newline_from_empty_row, .init = test_editor_create_replace_mode,
     .fini = test_editor_destroy) {
    struct CusorPosition *cursor_position = &test_editor->cursor_position;
    struct Buffer *buffer = &test_editor->buffer;

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 0));
    cr_assert(eq(int, buffer->row_length, 1));

    char c = '\n';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 1));
    cr_assert(eq(int, cursor_position->column, 0));
    cr_assert(eq(int, buffer->row_length, 2));
}

Test(editor_replace, newline_from_nonempty_row, .init = test_editor_create_replace_mode,
     .fini = test_editor_destroy) {
    struct CusorPosition *cursor_position = &test_editor->cursor_position;
    struct Buffer *buffer = &test_editor->buffer;

    char c = 'A';
    editor_parse_input(test_editor, &c);
    c = 'B';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 2));
    cr_assert(eq(int, buffer->row_length, 1));

    c = '\n';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 1));
    cr_assert(eq(int, cursor_position->column, 0));
    cr_assert(eq(int, buffer->row_length, 2));
}
