#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "commands.h"
#include "main.h"

void display_terminal() {
  write(STDOUT_FILENO, WELCOME_MESSAGE, strlen(WELCOME_MESSAGE));
}

void display_prompt() { write(STDOUT_FILENO, PROMPT, strlen(PROMPT)); }

int main() {

  display_terminal();
  display_prompt();

  while (1) {
    // Commande utilisateur
    char command_buffer[MAX_COMMAND_LENGTH];
    ssize_t user_input =
        read(STDIN_FILENO, command_buffer, MAX_COMMAND_LENGTH - 1);
    command_buffer[user_input - 1] =
        '\0'; // remplace le enter (=/n) par \0 pour que la commande soit bien
              // terminée

    pid_t pid;
    int status;

    pid = fork();

    if (pid != 0) { // Processus parent
      wait(&status);
      char buffer[BUFFER];

      // Affichage du statut de la dernière commande
      if (WIFEXITED(status)) {
        sprintf(buffer, "enseash [exit:%d] %% ", WEXITSTATUS(status));
      } else if (WIFSIGNALED(status)) {
        sprintf(buffer, "enseash [sig:%d] %% ", WTERMSIG(status));
      }

      write(STDOUT_FILENO, buffer, BUFFER);

    } else if (pid == 0) { // Processus enfant

      if (strcmp(command_buffer, "ls") == 0) {
        ls_command();

      } else if (strcmp(command_buffer, "exit") == 0) {
        write(STDOUT_FILENO, EXIT_MSG, strlen(EXIT_MSG));
        kill(pid, SIGINT);

      } else {
        display_prompt();
      }
    }
  }
}
