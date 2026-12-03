#include "functions.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_num_of_words_starting_with(char ch, const char *expression) {
    /* This function gets the number of words starting with
    a certain character */

    int count = 0;
    char *temp_expr = my_strdup(expression); // duplicates the expression, since strtok would change the given expression

    char *word = strtok(temp_expr, " ");

    // simple loop to count to number of words starting with the ch.
    while (word != NULL) {
        if (word[0] == ch)
            count++;

        word = strtok(NULL, " ");
    }

    // Cleanup
    free(temp_expr);
    temp_expr = NULL;

    return count;
}

char **split(const char *expression, const char *delimeter) {
    int total_words = num_of_words(expression, " ");
    char **tokenised_string = malloc(sizeof(char *) * total_words);

    // duplicates the expression, to avoid modifying the given expression
    char *temp_expr = my_strdup(expression);

    char *word = strtok(temp_expr, delimeter);

    int i = 0;

    // loop, which strips all the quotes, and expands all ~, and finally appends them to tokenised_string
    while (i < total_words && (word != NULL)) {
        tokenised_string[i] = my_strdup(word);

        if (string_has_char(tokenised_string[i], '\'') || string_has_char(tokenised_string[i], '"'))
            strip_quotes(tokenised_string[i]);

        expand_tilde(tokenised_string[i]);
        word = strtok(NULL, delimeter);
        i++;
    }

    tokenised_string[i] = NULL; /// sets the last one to NULL.

    // cleanup
    free(temp_expr);
    temp_expr = NULL;

    return tokenised_string;
}

int num_of_words(const char *expression, const char *delimeter) {
    int words = 0;
    char *temp_expr = my_strdup(expression); // duplicates it to avoid modifying the given expression

    // seperates the word based on the given delimeter
    char *word = strtok(temp_expr, delimeter);

    // if word is not null, increment the number of words.
    while (word != NULL) {
        words++;
        word = strtok(NULL, delimeter);
    }

    // cleanup
    free(temp_expr);
    temp_expr = NULL;

    return words;
}

char *my_strdup(const char *expression) {
    /* This function duplicates a string*/

    // Allocates the exact amount of memory needed(strlen then 1 for '\0')
    size_t size_needed = strlen(expression) + 1;
    char *new_expr = malloc(size_needed);
    strcpy(new_expr, expression);

    return new_expr;
}

ParsedLine parse_input(const char *expression) {
    /* Parses input and seperates it into cmd, flags, and args*/

    ParsedLine result = {0}; // Sets everything to zero to avoid garbage values

    // gets the total number of words based on spaces
    int total_words = num_of_words(expression, " ");

    // Take an example of ls -la ~/TextStuff/
    result.tokens = split(expression, " "); // results.tokens = {"ls", "-la", "~/TextStuff"}

    result.cmd = result.tokens[0]; // result.cmd = result.tokens[0] since cmd is always first. Now cmd is ls.

    /* Since almost all flags start with a -, this takes everything whose first letter == '-' and puts
    it into the result.flags 2D array. */
    int num_of_flags = get_num_of_words_starting_with('-', expression);
    result.flags = ALLOC_MEM(char *, num_of_flags);
    for (int i = 1; i < num_of_flags + 1; i++)
        result.flags[result.flag_count++] = result.tokens[i];

    // The index of the first arguement is obviously after the last flag.(flag_count = 1, ~/TextStuff = result.tokens[2], so flag_count + 1)
    int first_arg_index = result.flag_count + 1;
    int num_args = total_words - first_arg_index; // Args = 3 - 2, which is indeed one.
    result.args = ALLOC_MEM(char *, num_args);    // Allocates enough memory
    // populates result.args
    for (int i = result.flag_count + 1; i < total_words; i++)
        result.args[result.arg_count++] = result.tokens[i];

    return result;
}

void free_parsed_command(ParsedLine *result) {
    // Cleanup function
    for (int i = 0; result->tokens[i] != NULL; i++)
        free(result->tokens[i]);
    free(result->tokens);

    free(result->args);
    free(result->flags);

    result->args = NULL;
    result->cmd = NULL;
    result->flags = NULL;
    result->tokens = NULL;
}

CommandFunc get_function(const char *command, LookupTable arr[], size_t lookup_length) {
    // for loop to loop through the lookup table till the function is found, if found returns it, else returns NULL.
    for (size_t i = 0; i < lookup_length; i++) {
        if (strcmp(arr[i].command, command) == 0)
            return arr[i].func;
        else
            continue;
    }

    return NULL;
}

bool is_quote(char ch) { return ch == '\'' || ch == '"'; }

void strip_quotes(char *string) {
    /* Function to remove quotes*/
    int read_index = 0, write_index = 0;

    while (string[read_index] != '\0') {
        if (is_quote(string[read_index]))
            read_index++; // if it's a quote, doesn't write anything, effectively replacing it.
        else
            string[write_index++] = string[read_index++];
    }

    string[write_index] = '\0';
}

bool string_has_char(char *string, char ch) {
    /* Function to check if a string has a character.*/
    for (int i = 0; string[i] != '\0'; i++) {
        if (string[i] == ch)
            return true;
    }
    return false;
}

char *expand_tilde(char *input) {
    // Gets the length of the input, and the index of the tilde
    int input_length = strlen(input);
    int tilde_index = strcspn(input, "~");

    // Returns input if tilde is not there.
    if (tilde_index == input_length)
        return input;

    const char *home = getenv("HOME"); // Gets the path of home.

    int num_of_slashes_around_tilde = (tilde_index == 0 && input[tilde_index + 1] == '~') ? 1 : 0;

    if (input[tilde_index - 1] == '~')
        num_of_slashes_around_tilde++;

    if (input[tilde_index + 1] == '~')
        num_of_slashes_around_tilde++;

    size_t size_needed = input_length + strlen(home) - num_of_slashes_around_tilde + 1; // +1 for '\0'
    char *expanded_string = malloc(size_needed);
    expanded_string[0] = '\0';

    char *before_tilde = malloc(tilde_index + 1); // +1 for '\0'

    for (int i = 0; i < tilde_index - 1; i++)
        before_tilde[i] = input[i];

    char *after_tilde = my_strdup(input + tilde_index + 1);

    strcat(expanded_string, before_tilde);
    strcat(expanded_string, home);
    strcat(expanded_string, after_tilde);

    free(before_tilde);
    before_tilde = NULL;

    free(after_tilde);
    after_tilde = NULL;

    return expanded_string;
}