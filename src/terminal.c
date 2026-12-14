#include "terminal.h"
#include <termios.h>
#include <unistd.h>

#define TERM_ALT_BUF_ON "\x1b[?1049h"
#define TERM_ALT_BUF_OFF "\x1b[?1049l"
#define TERM_CLEAR_SCREEN "\x1b[2J"
#define TERM_CURSOR_HOME "\x1b[H"
#define TERM_RESET_VIEW TERM_CLEAR_SCREEN TERM_CURSOR_HOME

#define TERM_MOVE_CURSOR_LEFT "\x1b[1D"
#define TERM_MOVE_CURSOR_RIGHT "\x1b[1C"
#define TERM_MOVE_CURSOR_DOWN "\x1b[1B"
#define TERM_MOVE_CURSOR_UP "\x1b[1A"

static struct termios oldtio;

static void terminal_write(char *ansi) {
    write(STDIN_FILENO, ansi, sizeof(&ansi) - 1);
}

void terminal_config(void) {
    tcgetattr(STDIN_FILENO, &oldtio);

    struct termios raw = oldtio;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    terminal_write(TERM_ALT_BUF_ON);
}

void terminal_reset(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldtio);
    terminal_write(TERM_ALT_BUF_OFF);
}

void terminal_reset_view(void) { terminal_write(TERM_RESET_VIEW); }
