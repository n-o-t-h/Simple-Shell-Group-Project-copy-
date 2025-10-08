#ifndef HISTORY
#define HISTORY
#include "./history.h"
#endif
char *is_program(char *token_array, char **PATH);

void execute_program(char *path, char **token_array);

int num_arg_checker(int num_args, int num_wanted);

void get_path(int num_args);

void set_path(const char *value, int num_args);

void cd(const char *value, int num_args);

void alias(char **token_array, int num_args, AliasArray *alias_array);

void unalias(const char *name, int num_args, AliasArray *alias_array);

int is_command(char **token_array, History *history, int num_args, char **PATH,
               AliasArray *alias_array);
