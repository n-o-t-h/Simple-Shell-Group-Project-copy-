#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef HISTORY
#define HISTORY
#include "./history.h"
#endif

#ifndef INPUT
#define INPUT
#include "input.h"
#endif

#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif

#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif

// #ifndef ALIAS
// #define ALIAS
// #include "alias.h"
// #endif

#include "./commands.h"

#define REQUIRED_MAX_INPUT 512

typedef struct params {
  char *og_path;
  History history;
  AliasArray *alias_array;
} Params;

int run(Params *params, char *input_buff) {
  // get PATH
  char *exe_path = getenv("PATH");
  char **PATH = tokenize_2(exe_path, ":");

  char *user = getenv("USER");
  char *cwd = getcwd(NULL, 0);
  printf("%s:%s/ $ ", user, cwd);
  free(cwd);
  fgets(input_buff, MAX_INPUT + 1, stdin);

  if (strlen(input_buff) > REQUIRED_MAX_INPUT) {
    printf("Input was too long\n");

    clear_buff(input_buff);
    return 0;
  }

  // Tokenized input by whitespace
  char **token_array = tokenize_2(input_buff, "ws");
  if (token_array == NULL) {
    clear_buff(input_buff);
    //free_tokenize(token_array); // not correct
    return 0;
  }


  if (!is_history(token_array[0])) {
    history_add(&params->history, input_buff);
  } else {
    printf("COMMAND IS HISTORY\n");
  }

  token_array = if_alias_then_swap(token_array, params->alias_array);// Print each token in the tokens array on a newline
  int num_args = count_num_args(token_array);

  // Print each token in the tokens array on a newline
  int i = 0;
  while (token_array[i]) {
    printf("%d: {%s}  ", i, token_array[i]);
    i++;
  }
  printf("\n");

  /*
  Check if the first token is exit or <Ctrl-D>
  then free the malloc'd memory we used previously
  */
  // FIXME <CTRL-D> does not exit when done in middle of line has to be
  // pressed 2 times
  if (!strcmp(token_array[0], "exit") || !strcmp(token_array[0], "<Ctrl-D>")) {
    free_tokenize(token_array);
    free_tokenize(PATH);
    printf("Exiting smplsh...\n");
    return 1;
  }
  
  // Checks if input is a program/executable and deals accordingly
  char *program_path = is_program(token_array[0], PATH);
  if (program_path != NULL) {
    execute_program(program_path, token_array);
  } else if (is_command(token_array, &params->history, num_args, PATH,
                        params->alias_array) != 0) {
  } else {
    printf("smplsh: command not found: %s\n", token_array[0]);
  }

  // Clean up tokens and path
  free(program_path);
  program_path = NULL;

  clear_buff(input_buff);
  free_tokenize(token_array);
  free_tokenize(PATH);
  return 0;
}

// Runs at start up and initialises stuff
Params start_up(void) {

  Params params;
  char *home_path = getenv("HOME");
  chdir(home_path);

  params.og_path = getenv("PATH");

  params.alias_array = create_alias_array();
  params.history = create_history();
  load_alias(params.alias_array);
  history_load(&params.history);

  return params; 
}

// Runs as the last thing and ensures the memory is freed
void exiting(Params params) {
  // set PATH back to original
  setenv("PATH", params.og_path, 1);
  char *tmp = getenv("PATH");
  printf("Resetting Path to:\n%s\n", tmp);
  save_alias(params.alias_array);
  free_history(&params.history);
  free_alias_array(params.alias_array);
}

int main(void) {
  int exit = 0;
  char input_buff[MAX_INPUT + 1] = {0};

  Params params = start_up();

  while (!exit) {
    exit = run(&params, input_buff);
  }

  exiting(params);

  return 1;
}
