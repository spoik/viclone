#include "../../../src/editor.h"
#include "../../test_editor.h"
#include <criterion/criterion.h>
#include <criterion/internal/new_asserts.h>

Test(editor_parse_input, command_i, .init = test_editor_create,
     .fini = test_editor_destroy) {
    test_editor->mode = MODE_COMMAND;

    cr_assert(eq(int, test_editor->mode, MODE_COMMAND));

    char c = 'i';
    editor_parse_input(test_editor, &c);

    cr_assert(eq(int, test_editor->mode, MODE_REPLACE));
}
