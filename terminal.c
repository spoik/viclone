#include <termios.h>
#include <unistd.h>
#include "terminal.h"

#define TERM_ALT_BUF_ON     "\x1b[?1049h"
#define TERM_ALT_BUF_OFF    "\x1b[?1049l"
#define TERM_CLEAR_SCREEN   "\x1b[2J"
#define TERM_CURSOR_HOME    "\x1b[H"
#define TERM_RESET_VIEW     TERM_CLEAR_SCREEN TERM_CURSOR_HOME

static struct termios oldtio;

void config_terminal(void) {
	tcgetattr(STDIN_FILENO, &oldtio);

	struct termios raw = oldtio;
	raw.c_lflag &= ~(ICANON | ECHO | ISIG);
	raw.c_cc[VMIN] = 1;
	raw.c_cc[VTIME] = 0;

	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	write(STDIN_FILENO, TERM_ALT_BUF_ON, sizeof(TERM_ALT_BUF_ON) - 1);
}

void reset_terminal(void) {
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldtio);
	write(STDIN_FILENO, TERM_ALT_BUF_OFF, sizeof(TERM_ALT_BUF_OFF) - 1);
}

void reset_terminal_view(void) {
	write(STDIN_FILENO, TERM_RESET_VIEW, sizeof(TERM_RESET_VIEW) - 1);
}
