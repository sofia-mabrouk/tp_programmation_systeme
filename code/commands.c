#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> 
#include <sys/wait.h>

#include "commands.h"

int ls_command(void) {

    pid_t pid = fork();
    if (pid == 0) //child process
    {
        char *args[] = {"ls", NULL};
        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);

    }
    else if (pid > 0) //parent process
    {
        waitpid(pid, NULL, 0);
    }
    else
    {
        write(STDOUT_FILENO, ERROR_MSG, strlen(ERROR_MSG));
        return EXIT_FAILURE;
    }
}

int exit_command(void) {
    write(STDOUT_FILENO, EXIT_MSG, strlen(EXIT_MSG));
    exit(EXIT_SUCCESS);
}