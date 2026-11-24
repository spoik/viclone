#include <stdio.h>
#include <unistd.h>
#include <termios.h>

static struct termios oldtio;

void config_terminal() {
	tcgetattr(STDIN_FILENO, &oldtio);

	struct termios raw = oldtio;
	raw.c_lflag &= ~(ICANON | ECHO | ISIG);
	raw.c_cc[VMIN] = 1;
	raw.c_cc[VTIME] = 0;

	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main() {
	config_terminal();

	printf("Hello World\n");

	char c;
	while (read(STDIN_FILENO, &c, 1) == 1) {
		// if ctl + c
		if (c == 3) break;
	}

	// Rest terminal configuration.
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldtio);

	return 0;
}
