#define MAX_COMMAND_LENGTH 128
#define ERROR_MSG "Error during the child process creation.\n"
#define EXIT_MSG "Exiting the shell...\n"

#define PROMPT_EXIT "enseash [exit:%d] %%"
#define PROMPT_SIGNAL "enseash [sig:%d] %%"
#define BUFFER 128

int ls_command(void);
int exit_command(void);