#include "../src/editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>
#include <criterion/internal/test.h>
#include <criterion/new/assert.h>
#include <stdlib.h>
#include <string.h>

static struct Editor *editor;

void init(void) {
    editor = malloc(sizeof(*editor));

    if (editor == NULL) {
        cr_fail("Failed to malloc editor.");
    }

    memset(editor, 0, sizeof(*editor));
    int result = editor_init(editor);

    if (result != 0) {
        cr_fail("Failed to init editor.");
    }
}
void fini(void) {
    editor_deinit(editor);
    free(editor);
}

void row_set_contents(struct Row *row, char *contents) {
    int length = strlen(contents);
    strncpy(row->contents, contents, sizeof(contents) - 1);
    row->length = length;
}

Test(editor, editor_cursor_row, .init = init, .fini = fini) {
    struct Buffer *buffer = &editor->buffer;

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
    cursor_row = editor_cursor_row(editor);
    cr_assert(eq(str, cursor_row->contents, row1_contents));

    editor->cursor_position.row = 1;
    cursor_row = editor_cursor_row(editor);
    cr_assert(eq(str, cursor_row->contents, row2_contents));
}

Test(editor, editor_parse_input, .init = init, .fini = fini) {
    editor->mode = MODE_COMMAND;
    editor->buffer.row_length++;

    cr_assert(eq(int, editor->cursor_position.row, 0));

    char c = 'j';
    editor_parse_input(editor, &c);

    cr_assert(eq(int, editor->cursor_position.row, 1));
}
