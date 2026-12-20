#include "editor_test.h"
#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <stdio.h>
#include <stdlib.h>

struct Editor *test_editor = NULL;

void create_editor(void) {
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
void destroy_editor(void) {
    editor_deinit(test_editor);
    free(test_editor);
}
