#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(){
	int pipefd[2];
	pid_t pid;
	char buffer[100];
	char *message = "Hello from parent!";

	//TODO: Create pip using pipe(pipefd), check for errors (pipe returns -1 on failure)
	if (pipe(pipefd) == -1) {
		perror("Pipe failed.");
		exit(1);
	}
	
	//TODO:Fork the process
	pid = fork();
	if(pid == -1){
		perror("Fork failed.");
		exit(1);
	}
	
	if(pid == 0) {
		//child process
		close(pipefd[1]);//close the write end
		read(pipefd[0], buffer, sizeof(buffer));//read from pipe into buffer
		printf("Child received: %s\n",buffer);//print recieved message
		close(pipefd[0]);//close the read end
	}else{
		//parent process
		close(pipefd[0]);//close the read end;
		write(pipefd[1], message, strlen(message) + 1);//write message to pipe
		close(pipefd[1]);//close write end
		wait(NULL);//wait for child to finish
	}
	
	return 0;
}
