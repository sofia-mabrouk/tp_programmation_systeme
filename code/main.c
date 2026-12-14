#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> 

#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA.\n Pour quitter, tapez 'exit'.\n enseash %"

void display_welcome_prompt(){
    write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
}

int main() {
    display_welcome_prompt();
    return EXIT_SUCCESS;
}