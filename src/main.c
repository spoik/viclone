#include "editor.h"
#include "terminal.h"
#include <unistd.h>

void read_and_render(void) {
    reset_terminal_view();

    char character;
    struct Editor editor = {.mode = MODE_COMMAND};
    editor_init(&editor);

    while (read(STDIN_FILENO, &character, 1) == 1) {
        // ctl + c
        if (character == 3)
            break;

        editor_parse_input(&editor, &character);

        reset_terminal_view();
        editor_write_buffer(&editor);
    }

    editor_deinit(&editor);
}

int main(void) {
    config_terminal();
    read_and_render();
    reset_terminal();

    return 0;
}
