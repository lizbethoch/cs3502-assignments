#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <signal.h>

volatile sig_atomic_t shutdown_flag = 0;

void handle_sigint(int sig){
	shutdown_flag = 1;
}

void handle_sigusr1(int sig){
	write(STDERR_FILENO, "Producer: SIGUSR1 received\n", 27);
}

int main(int argc, char *argv[]) {
	FILE *input = stdin;
	char *filename = NULL;
	int buffer_size = 4096;
	
	struct sigaction sa;
	sa.sa_handler = handle_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);

	int opt;
	while((opt = getopt(argc, argv, "f:b:")) != -1){
		switch(opt){
			case 'f':
				filename = optarg;
				break;
			case 'b':
				buffer_size = atoi(optarg);
				break;
			default:
				fprintf(stderr, "Usage: %s [-f file] [-b size]\n", argv[0]);
				exit(1);
		}
	}
	
	if(filename){
		input = fopen(filename, "r");
		if(!input ) {
		perror("fopen");
		exit(1);
		}
	}
	
	char buffer[buffer_size];
	size_t bytes;

	while(!shutdown_flag && (bytes = fread(buffer, 1, buffer_size, input)) > 0) {
		fwrite(buffer, 1 , bytes, stdout);
	}

	if(filename){
		fclose(input);
	}

	return 0;
}
