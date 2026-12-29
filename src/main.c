#include "editor.h"
#include "terminal.h"
#include <unistd.h>

void read_and_render(void) {
    terminal_reset_view();

    char character;
    struct Editor editor = {.mode = MODE_COMMAND};
    editor_init(&editor);

    while (read(STDIN_FILENO, &character, 1) == 1) {
        // ctl + c
        if (character == 3)
            break;

        editor_parse_input(&editor, &character);

        terminal_reset_view();
        editor_write_buffer(&editor, STDIN_FILENO);
    }

    editor_deinit(&editor);
}

int main(void) {
    terminal_config();
    read_and_render();
    terminal_reset();

    return 0;
}
