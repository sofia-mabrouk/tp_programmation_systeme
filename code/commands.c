#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "commands.h"

int ls_command(void) {
  char *args[] = {"ls", NULL};
  execvp(args[0], args);
  perror("execvp");
  exit(EXIT_SUCCESS);
}

int exit_command(void) {
  write(STDOUT_FILENO, EXIT_MSG, strlen(EXIT_MSG));
  exit(EXIT_SUCCESS);
}