#include "../src/editor.h"
#include "test_editor.h"
#include "test_editor.h"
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

Test(editor_cursor_row, basic, .init = test_editor_create, .fini = test_editor_destroy) {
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
