#include "../../../src/editor.h"
#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_replace, escape, .init = test_editor_create_replace_mode,
     .fini = test_editor_destroy) {
    struct CusorPosition *cursor_position = &test_editor->cursor_position;

    char c = 'A';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 1));
    cr_assert(eq(int, test_editor->mode, MODE_REPLACE));

    c = 27;
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, cursor_position->row, 0));
    cr_assert(eq(int, cursor_position->column, 0));
    cr_assert(eq(int, test_editor->mode, MODE_COMMAND));
}
