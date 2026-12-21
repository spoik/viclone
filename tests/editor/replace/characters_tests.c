#include "../../../src/editor.h"
#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_replace, characters, .init = test_editor_create_replace_mode,
     .fini = test_editor_destroy) {
    struct Row *row = editor_cursor_row(test_editor);
    struct CusorPosition *cursor_position = &test_editor->cursor_position;

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 0));
    cr_assert(eq(chr, row->length, 0));

    char c = 'A';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 1));
    cr_assert(eq(chr, row->length, 1));
    cr_assert(eq(chr, row->contents[0], 'A'));

    c = 'B';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 2));
    cr_assert(eq(chr, row->length, 2));
    cr_assert(eq(chr, row->contents[0], 'A'));
    cr_assert(eq(chr, row->contents[1], 'B'));
}
