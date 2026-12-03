#include "functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void cat(ParsedLine *line) {
    /* Reads all the contents of a file
       and displays it on the terminal*/

    // Safeguard incase no args are given
    if (line->args[0] == NULL)
        return;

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