#include <unistd.h>
#include <termios.h>

#define TERM_ALT_BUF_ON     "\x1b[?1049h"
#define TERM_ALT_BUF_OFF    "\x1b[?1049l"
#define TERM_CLEAR_SCREEN   "\x1b[2J"
#define TERM_CURSOR_HOME    "\x1b[H"
#define TERM_RESET_VIEW     TERM_CLEAR_SCREEN TERM_CURSOR_HOME

static struct termios oldtio;

ssize_t write_stdin(const void *buffer, size_t size) {
	return write(STDIN_FILENO, buffer, size);
}

void config_terminal() {
	tcgetattr(STDIN_FILENO, &oldtio);

	struct termios raw = oldtio;
	raw.c_lflag &= ~(ICANON | ECHO | ISIG);
	raw.c_cc[VMIN] = 1;
	raw.c_cc[VTIME] = 0;

	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	write_stdin(TERM_ALT_BUF_ON, sizeof(TERM_ALT_BUF_ON) - 1);
}

void reset_terminal() {
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldtio);
	write_stdin(TERM_ALT_BUF_OFF, sizeof(TERM_ALT_BUF_OFF) - 1);
}

void read_and_render() {
	write_stdin(TERM_RESET_VIEW, sizeof(TERM_RESET_VIEW) - 1);
	
	char c;
	char buffer[100];
	int position = 0;

	while (read(STDIN_FILENO, &c, 1) == 1) {
		// if ctl + c
		if (c == 3) break;

		// Backaspace
		if (c ==127) {
			buffer[position] = ' ';
			if (position > 0) position--;
		// TODO: Find out why this check isn't preventing characters outside of A-Z from being printed.
		} else if (c >= 65 || c <= 90) {
			buffer[position++] = (int)c;
		} else {
			continue;
		}

		write_stdin(TERM_RESET_VIEW, sizeof(TERM_RESET_VIEW) - 1);
		write_stdin(&buffer, position);
	}
}

int main() {
	config_terminal();

	read_and_render();

	reset_terminal();

	return 0;
}
