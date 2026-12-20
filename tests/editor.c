#include "../src/editor.h"
#include "editor_test.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>
#include <criterion/internal/test.h>
#include <criterion/new/assert.h>
#include <string.h>

void row_set_contents(struct Row *row, char *contents) {
    int length = strlen(contents);
    strncpy(row->contents, contents, sizeof(contents) - 1);
    row->length = length;
}

Test(editor_cursor_row, basic, .init = create_editor, .fini = destroy_editor) {
    struct Buffer *buffer = &test_editor->buffer;

    // Setup
    struct Row *row1 = &buffer->rows[0];

    char *row1_contents = "row 1";
    row_set_contents(row1, row1_contents);

    struct Row *row2 = &buffer->rows[1];

    char *row2_contents = "row 2";
    row_set_contents(row2, row2_contents);

    // Subject
    struct Row *cursor_row;

    // Assert
    cursor_row = editor_cursor_row(test_editor);
    cr_assert(eq(str, cursor_row->contents, row1_contents));

    test_editor->cursor_position.row = 1;
    cursor_row = editor_cursor_row(test_editor);
    cr_assert(eq(str, cursor_row->contents, row2_contents));
}

// k command tests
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

// h command tests

Test(editor_parse_input, command_h_no_character_left, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'h';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(editor_parse_input, command_h_character_left, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;
    test_editor->cursor_position.column = 1;

    cr_assert(eq(int, test_editor->cursor_position.column, 1));

    char c = 'h';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

// l command tests

Test(editor_parse_input, command_l_no_character_right, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'l';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(editor_parse_input, command_l_1_character_right, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;

    struct Row *row = editor_cursor_row(test_editor);
    row->contents[0] = 'a';
    row->length++;

    cr_assert(eq(int, test_editor->cursor_position.column, 0));

    char c = 'l';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->cursor_position.column, 0));
}

Test(ditor_parse_input, command_l_2_characters_right, .init = create_editor,
     .fini = destroy_editor) {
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

// i command tests

Test(editor_parse_input, command_i, .init = create_editor,
     .fini = destroy_editor) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->mode, MODE_COMMAND));

    char c = 'i';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->mode, MODE_REPLACE));
}
