#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int sig) {
	_exit(0);
}

int main() {
	signal(SIGINT, sigint_handler);

	printf("Hello World\n");

	while (1);

	return 0;
}
