#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> 

#include "main.h"
#include "commands.h"

void display_terminal(){
    write(STDOUT_FILENO, WELCOME_MESSAGE, strlen(WELCOME_MESSAGE));
    write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
}

int main() {
    display_terminal();
    while (1){
        write(STDOUT_FILENO, PROMPT, strlen(PROMPT));

        char command_buffer[MAX_COMMAND_LENGTH];
        ssize_t user_input = read(STDIN_FILENO, command_buffer, MAX_COMMAND_LENGTH-1);
        command_buffer[user_input - 1] = '\0'; //remplace le enter (=/n) par \0 pour que la commande soit bien terminée
        
        if (strcmp(command_buffer, "ls") == 0){
                ls_command();
        }
        else if (strcmp(command_buffer, "exit") == 0){
            {
                exit_command();
            }
        }
    }
}