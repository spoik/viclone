#include "../../../src/editor.h"
#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_parse_input, command_l_no_character_right, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'l';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(editor_parse_input, command_l_1_character_right, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;

    struct Row *row = editor_cursor_row(test_editor);
    row->contents[0] = 'a';
    row->length++;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'l';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(ditor_parse_input, command_l_2_characters_right, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;

    struct Row *row = editor_cursor_row(test_editor);
    row->contents[0] = 'a';
    row->contents[1] = 'b';
    row->length += 2;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'l';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 1));
}

