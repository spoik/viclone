#include <unistd.h>
#include "terminal.h"

ssize_t write_stdin(const void *buffer, size_t size) {
	return write(STDIN_FILENO, buffer, size);
}

void read_and_render(void) {
	reset_terminal_view();
	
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

		reset_terminal_view();
		write_stdin(&buffer, position);
	}
}

int main(void) {
	config_terminal();

	read_and_render();

	reset_terminal();

	return 0;
}
