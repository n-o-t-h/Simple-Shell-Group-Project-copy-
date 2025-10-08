#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef INPUT
#define INPUT
#include "input.h"
#endif

#ifndef HISTORY
#define HISTORY
#include "./history.h"
#endif

#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif

#include "commands.h"

int num_to_int(const char c) { return c - '0'; }

/* Loops through the array of directories given in variable passed as PATH
checks each directory for a program passed in the program variable that is
executable returns the path to the program if found return NULL if the program
is not found.
*/
char *is_program(char *program, char **PATH) {
  int i = 0;
  while (PATH[i]) {
    int buffer_size = strlen(PATH[i]) + strlen(program) + 2;
    char *buffer = calloc(buffer_size, sizeof(char));
    snprintf(buffer, buffer_size, "%s/%s", PATH[i], program);
    if (!access(buffer, X_OK)) {
      return buffer;
    };
    free(buffer);
    i++;
  }
  return NULL;
}

/* Takes in a path to an executable program and a token array of arguments with
token[0] being the program name, it will fork and execute the program with
arguments and force parent process to wait until child finishes
*/
void execute_program(char *path, char **token_array) {

  pid_t pid = fork();
  if (pid < 0) {
    printf("Error creating a fork in execute_program()");
    return;
  } else if (pid == 0) {
    execv(path, token_array);
    perror("smplsh: Could not execute program");
  } else {
    wait(NULL);
  }
}

/* Builtin command that prints the current environment PATH variable  */
void get_path(int num_args) {
  // int result = num_arg_checker(num_args, 0);
  if (num_args > 0) {
    printf("smplsh: getpath command: Too many arguments (%d), doesn't need any\n", num_args);
  } else {
    char *PATH = getenv("PATH");
    printf("Current path: %s\n", PATH);
  }
}

/* Builtin command that sets the current environment PATH variable to whatever
 * was passed as value */
void set_path(const char *value, int num_args) {
  // int result = num_arg_checker(num_args, 1);
  if (num_args < 1) {
    printf("smplsh: setpath command: Too few arguments (%d), needs exactly one\n", num_args);
  } else if (num_args > 1) {
    printf("smplsh: setpath command: Too many arguments (%d), needs exactly one\n", num_args);
  } else {
    setenv("PATH", value, 1);
  }
}

void cd(const char *value, int num_args) {
  if (num_args == 1) {
    if (!strcmp(value, "..")) {
      if (chdir("..") == -1)
        perror("smplsh: cd command");
    } else {
      if (chdir(value) == -1) {
        char str[100] = "smplsh: cd command with '";
        strcat(strcat(str, value), "' failed");
        perror(str);
      }
    }
  } else if (num_args == 0) {
    if (chdir(getenv("HOME")) == -1)
      perror("smplsh: cd command");
  } else {
    printf("smplsh: cd command: Too many arguments (%d), needs max one\n", num_args);
  }
}

void alias(char **token_array, int num_args, AliasArray *alias_array) {
  // int result = num_arg_checker(num_args, 2);
  if(num_args == 1){
    printf("smplsh: alias add command: not enough arguments (%d), needs at least two\n", num_args);
  } else if (num_args > 1) {
    // printf("smplsh: alias command: Good stuff - aliasing \n");
    add_alias(token_array, num_args, alias_array);
  } else {
    // printf("smplsh: alias command: printing alias_array\n);
    print_alias(alias_array);
  }
}

void unalias(const char *name, int num_args, AliasArray *alias_array) {
  // int result = num_arg_checker(num_args, 1);
  if (num_args == 1){
    printf("smplsh: unaliasing\n");
    delete_alias(name, alias_array);
  } else if (num_args > 1) {
    printf("smplsh: unalias command: Too many arguments (%d), needs exactly one\n", num_args);
  } else {
    printf("smplsh: unalias command: Too few arguments (%d), needs exactly one\n", num_args);
  }
}

void cmd_history(History *history, int num_args) {
  if (num_args > 0) {
    printf("smplsh: history: Too many arguments (%d), doesn't need any\n", num_args);
    printf("%d\n", num_args);
  } else {
    history_print(history);
  }
}

/* Handles history commands for repeating inputs from the history circular array
should only be called after checking that the first character is a ! as all
history commands share this aspect

*/
void cmd_repeat(const char *token, History *history, int num_args, char **PATH,
                AliasArray *alias_array) {
  // Check if history exists
  if (*history->history == NULL) {
    printf("History is empty\n");
    return;
  }
  // Check for right number of arguments
  if (num_args > 0) {
    printf("smplsh: history repeat: Too many arguments (%d), doesn't need any\n", num_args);
    return;
  }
  // !!
  if (!strcmp(token, "!!")) {
    history_execute(history, history->size - 1, PATH, alias_array);

    // !-<num>
  } else if (token[1] == '-') {
    char *endptr;
    int index = (int)strtol(&token[2], &endptr, 10);
    if (*endptr != '\0') {
      printf("Error: Invalid command format\n");
      printf("Example: !-<num>\n");
    } else if (index > (history->size - 1) || index < 0) {
      printf("Error: Invalid number\n");
      printf("Valid numbers are between 0 and %d\n", history->size - 1);
    } else {
      history_execute(history, history->size - 1 - index, PATH, alias_array);
    }

    // !<num>
  } else if (token[1] > '0' || token[1] < '9') {
    char *endptr;
    int index = (int)strtol(&token[1], &endptr, 10) - 1;
    if (*endptr != '\0') {
      printf("Error: Invalid command format\n");
      printf("Example: !<num>\n");
    } else if (index > (history->size) || index < 0) {
      printf("Error: Invalid number\n");
      printf("Valid numbers are between 1 and %d\n", history->size);
    } else {
      history_execute(history, index, PATH, alias_array);
    }

    // Not a valid ! command
  } else {
    printf("smplsh: command not found %s\n", token);
  }
}

// checks if first token is a command, if yes calls the relevant function
int is_command(char **token_array, History *history, int num_args, char **PATH,
               AliasArray *alias_array) {

  if (!strcmp(token_array[0], "getpath")) {
    get_path(num_args);
    return 1;
  } else if (!strcmp(token_array[0], "setpath")) {
    set_path(token_array[1], num_args);
    return 1;
  } else if (!strcmp(token_array[0], "cd")) {
    cd(token_array[1], num_args);
    return 1;
  } else if (!strcmp(token_array[0], "alias")) {
    alias(token_array, num_args, alias_array);
    return 1;
  } else if (!strcmp(token_array[0], "unalias")) {
    unalias(token_array[1], num_args, alias_array);
    return 1;
  } else if (!strcmp(token_array[0], "history")) {
    cmd_history(history, num_args);
    return 1;
  } else if (token_array[0][0] == '!') {
    cmd_repeat(token_array[0], history, num_args, PATH, alias_array);
    return 1;
  } else {
    return 0;
  }
}
