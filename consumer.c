#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>
#include <signal.h>

volatile sig_atomic_t shutdown_flag = 0;
volatile sig_atomic_t lines = 0;
volatile sig_atomic_t chars = 0;

void handle_sigint(int sig){
	shutdown_flag = 1;
}

void handle_sigusr1(int sig){
	char msg[100];
	int len = snprintf(msg, sizeof(msg), "SIGUSR1: lines=%d chars=%d\n", lines, chars);
	write(STDERR_FILENO, msg, len);
}

int main(int argc, char *argv[]) {
	int opt;
	int max_lines = -1;
	int verbose = 0;

	struct sigaction sa;
	sa.sa_handler = handle_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);

	while((opt = getopt(argc, argv, "n:v")) != -1) {
		switch (opt) {
			case 'n':
				max_lines = atoi(optarg);
				break;
			case 'v':
				verbose = 1;
				break;
			default:
				fprintf(stderr, "Usage: %s [-n max] [-v]\n", argv[0]);
				exit(1);
		}
	}

	char buffer[1024]; 
	int lines = 0;
	int chars = 0;

	while(!shutdown_flag && fgets(buffer, sizeof(buffer), stdin)) {
		lines++;
		chars += strlen(buffer);

		if(verbose){
			printf("%s", buffer);
		}

		if(max_lines > 0 && lines >= max_lines){
			break;
		}
	}

	fprintf(stderr, "Lines: %d\nCharacters: %d\n", lines, chars);
	return 0;
}
