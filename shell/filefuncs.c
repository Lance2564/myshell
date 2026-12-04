#include "functions.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void cat(ParsedLine *line) {
    /* Reads all the contents of a file
       and displays it on the terminal*/

    FILE *p_file = fopen(line->args[0], "r"); // opens the file

    // If the file could not be opened, informs the user and function exits
    if (p_file == NULL) {
        printf("cat: %s: No such file or directory", line->args[0]);
        return;
    }

    char buffer[128]; // The buffer, where the read input is stored
    while (fgets(buffer, sizeof(buffer), p_file) != NULL)
        printf("%s", buffer); // prints the buffer

    // closes the file to avoid a memory leak, and to let other functions access it, if needed
    fclose(p_file);
}

void echo(ParsedLine *line) {
    // for loop to print all the args
    for (int i = 0; i < line->arg_count; i++) {
        printf("%s", line->args[i]);

        // puts a space between the args so it's Hello World! and not HelloWorld!, since it's split on spaces
        putchar(' ');
    }

    // newline so that you don't get Hello World!$, but rather, Hello World! then on a newline $
    putchar('\n');
}

void cd(ParsedLine *line) {
    const char *home = getenv("HOME");

    // if no args are given, chdir() into the home directory.
    if (line->args[0] == NULL) {
        chdir(home);
        return;
    }

    // attempts to change directory, and stores the status code.
    int result = chdir(line->args[0]);

    // A code of -1 means that the directory does not exist.
    if (result == -1)
        printf("cd: The directory '%s' does not exist\n", line->args[0]);

    return;
}

void pwd(ParsedLine *line) {
    (void)line; // to suppress unused params warning
    char cwd[1024];

    // Prints the current working directory
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
        return;
    }

    // If SOMEHOW, pwd fails, gives an error message and returns
    else {
        perror("pwd");
        return;
    }
}

void execute_external_command(ParsedLine *line) {
    int pid = fork();

    if (pid < 0) // fork returns -1 on failure
        return;

    if (pid == 0) {
        // Allocates enough memory for the array to hold all the commands, flags, and arguments

        size_t total_size = 1 + line->flag_count + line->arg_count + 1; // 1 for cmd, 1 for NULL.
        char **cmd_and_args = ALLOC_MEM(char *, 1 + total_size);

        int index = 0; // index being worked on, decided to use this to not have to deal with offset arithmetic
        cmd_and_args[index++] = line->cmd;

        // populates the array with all the flags
        for (int i = 0; i < line->flag_count; i++)
            cmd_and_args[index++] = line->flags[i];

        // populates the array with all the arguements
        for (int i = 0; i < line->arg_count; i++)
            cmd_and_args[index++] = line->args[i];

        cmd_and_args[index] = NULL; // sets last index to NULL for execvp

        // executes the command
        execvp(cmd_and_args[0], cmd_and_args);

        // since execvp just returns, this part will only run if something went wrong
        printf("myshell: Unknown command: %s\n", cmd_and_args[0]);

        // Cleanup and return
        free(cmd_and_args);
        return;
    }
    else {
        // waits for the process to end.
        int status;
        waitpid(pid, &status, 0);
    }
}