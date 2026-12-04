#include "functions.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    char user_input[MAX_CMD_SIZE];

    // The lookup table of commands:respective func
    LookupTable function_name_and_function[] = {
        {"cat", cat},
        {"echo", echo},
        {"cd", cd},
        {"pwd", pwd},
    };

    // length of the lookup table, used to loop through it and find the corresponding func
    size_t lookup_table_size = sizeof(function_name_and_function) / sizeof(function_name_and_function[0]);

    while (1) {
        printf("$ ");
        fgets(user_input, sizeof(user_input), stdin);

        // removes the newline so that the function can be found(cat\n, does not have a func, only cat)
        user_input[strcspn(user_input, "\n")] = '\0';

        // gets the parsed command with all the cmd, flags, and args, along with their counts.
        ParsedLine total_command = parse_input(user_input);

        // gets the function needed.
        CommandFunc function = get_function(total_command.cmd, function_name_and_function, lookup_table_size);

        // if it could not find the function, informs the user and exits
        if (function != NULL) {
            function(&total_command);
            continue;
        }

        // executes the command, if the command is not a builtin
        execute_external_command(&total_command);

        // Cleanup
        free_parsed_command(&total_command);
    }

    return 0;
}
