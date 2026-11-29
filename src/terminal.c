#include "terminal.h"
#include <termios.h>
#include <unistd.h>

static struct termios oldtio;

void config_terminal(void) {
    tcgetattr(STDIN_FILENO, &oldtio);

    struct termios raw = oldtio;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    write_terminal_command(TERM_ALT_BUF_ON);
}

void reset_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldtio);
    write_terminal_command(TERM_ALT_BUF_OFF);
}

void reset_terminal_view(void) { write_terminal_command(TERM_RESET_VIEW); }

void write_terminal_command(char *ansi) {
    write(STDIN_FILENO, ansi, sizeof(&ansi) - 1);
}
