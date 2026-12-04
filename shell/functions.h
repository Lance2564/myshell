#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdbool.h>
#include <stddef.h>
#define MAX_CMD_SIZE 128
#define ALLOC_MEM(type, count) (malloc(sizeof(type) * (size_t)(count)))

typedef struct {
    char *cmd;
    char **flags;
    int flag_count;
    char **args;
    int arg_count;
    char **tokens;
} ParsedLine;

typedef void (*CommandFunc)(ParsedLine *);
typedef struct {
    char command[MAX_CMD_SIZE];
    CommandFunc func;
} LookupTable;

// parsefuncs.c functions
int get_num_of_words_starting_with(char ch, const char *expression);
char **split(const char *expression, const char *delimeter);
int num_of_words(const char *expression, const char *delimeter);
char *my_strdup(const char *expression);
ParsedLine parse_input(const char *expression);
void free_parsed_command(ParsedLine *result);
CommandFunc get_function(const char *command, LookupTable arr[], size_t lookup_length);
void strip_quotes(char *str);
bool is_quote(char ch);
bool string_has_char(char *string, char ch);
char *expand_tilde(char *input);

// filefuncs.c functions
void cat(ParsedLine *line);
void echo(ParsedLine *line);
void cd(ParsedLine *line);
void pwd(ParsedLine *line);
void execute_external_command(ParsedLine *line);

#endif