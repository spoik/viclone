#include "../src/editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/test.h>
#include <criterion/new/assert.h>
#include <string.h>

struct Buffer *buffer;
struct Editor *editor;

void setup(void) {
    editor = &(struct Editor){};
    buffer = &editor->buffer;
}

void row_set_contents(struct Row *row, char *contents) {
    int length = strlen(contents);
    strncpy(row->contents, contents, sizeof(contents) - 1);
    row->length = length;
}

Test(editor, editor_cursor_row, .init = setup) {
    // Setup
    struct Row row1 = {};
    char *row1_contents = "row 1";
    row_set_contents(&row1, row1_contents);
    buffer->rows[0] = row1;

    struct Row row2 = {};
    char *row2_contents = "row 2";
    row_set_contents(&row2, row2_contents);
    buffer->rows[1] = row2;

    // Subject
    struct Row *cursor_row;

    // Assert
    cursor_row = editor_cursor_row(editor);
    cr_assert(eq(str, cursor_row->contents, row1_contents));

    editor->cursor_position.row = 1;
    cursor_row = editor_cursor_row(editor);
    cr_assert(eq(str, cursor_row->contents, row2_contents));
}
