#include "terminal.h"
#include <stdio.h>
#include <unistd.h>

#define MODE_COMMAND 0
#define MODE_REPLACE 1

int parse_command(char *character, int *cursor_position) {
    switch (*character) {
        case 'i':
            return MODE_REPLACE;
        case 'h':
            *cursor_position = *cursor_position - 1;
            break;
        case 'l':
            *cursor_position = *cursor_position + 1;
            break;
    }

    return MODE_COMMAND;
}

void read_and_render(void) {
    reset_terminal_view();

    char c;
    char buffer[100];
    int cursor_position = 0;
    int cursor_position_length;
    int length = 0;
    int mode = MODE_COMMAND;

    while (read(STDIN_FILENO, &c, 1) == 1) {
        // ctl + c
        if (c == 3)
            break;

        if (mode == MODE_COMMAND) {
            mode = parse_command(&c, &cursor_position);
        } else {
            // Escape
            if (c == 27) {
                mode = MODE_COMMAND;
                continue;
                // Backaspace
            } else if (c == 127) {
                buffer[cursor_position - 1] = ' ';
                if (cursor_position > 0) {
                    cursor_position--;
                    length--;
                }
                // TODO: Find out why this check isn't preventing characters
                // outside of A-Z from being printed.
            } else if (c >= 65 || c <= 90) {
                buffer[cursor_position++] = (int)c;
                if (cursor_position >= length)
                    length++;
            } else {
                continue;
            }
        }

        // position cursor
        cursor_position_length =
            sprintf(buffer + length, "\x1b[%dG", cursor_position + 1);

        reset_terminal_view();
        write(STDIN_FILENO, &buffer, length + cursor_position_length);
    }
}

int main(void) {
    config_terminal();

    read_and_render();

    reset_terminal();

    return 0;
}
