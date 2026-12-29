#include "tests/test_editor.h"
#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <stdio.h>
#include <stdlib.h>

struct Editor *test_editor = NULL;

void test_editor_create(void) {
    test_editor = malloc(sizeof(*test_editor));

    if (test_editor == NULL) {
        cr_fail("Failed to malloc editor.");
    }

    memset(test_editor, 0, sizeof(*test_editor));
    int result = editor_init(test_editor);

    if (result != 0) {
        cr_fail("Failed to init editor.");
    }
}

void test_editor_create_command_mode(void) {
    test_editor_create();
    test_editor->mode = MODE_COMMAND;
}

void test_editor_create_replace_mode(void) {
    test_editor_create();
    test_editor->mode = MODE_REPLACE;
}

void test_editor_destroy(void) {
    editor_deinit(test_editor);
    free(test_editor);
}
