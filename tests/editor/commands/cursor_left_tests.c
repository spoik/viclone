#include "../../../src/editor.h"
#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_parse_input, command_h_no_character_left, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'h';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(editor_parse_input, command_h_character_left, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;
    test_editor->cursor_position.column = 1;

    cr_assert(eq(int, test_editor->cursor_position.column, 1));

    char c = 'h';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}
