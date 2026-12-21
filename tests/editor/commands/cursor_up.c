#include "../../../src/editor.h"
#include "../../editor_test.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_parse_input, command_k_no_row_above, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->cursor_position.row, 0));

    char c = 'k';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.row, 0));
}

Test(editor_parse_input, command_k_row_above, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;
    test_editor->buffer.row_length++;
    test_editor->cursor_position.row = 1;

    cr_assert(eq(int, test_editor->cursor_position.row, 1));

    char c = 'k';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.row, 0));
}
