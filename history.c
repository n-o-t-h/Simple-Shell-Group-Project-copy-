#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef HISTORY
#define HISTORY
#include "./history.h"
#endif

#ifndef COMMAND
#define COMMAND
#include "./commands.h"
#endif

#ifndef INPUT
#define INPUT
#include "./input.h"
#endif

#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif

History create_history(void) {
  History history;
  char **hist_buff = calloc(MAX_LOCAL_HIST, sizeof(char *));
  history.history = hist_buff;
  history.size = 0;
  history.index = 0;
  history.length = MAX_LOCAL_HIST;
  return history;
}

int is_history(const char *token) {
  if (token[0] == '!' || !strcmp(token, "exit") || !strcmp(token, "<Ctrl-D>")) {
    return 1;
  } else {
    return 0;
  }
}

void free_history(History *history) {
  history_save(history);
  for (int i = 0; i < MAX_LOCAL_HIST; i++) {
    if (history->history[i] != NULL) {
      free(history->history[i]);
      history->history[i] = NULL;
    }
  }
  free(history->history);
  history->history = NULL;
}

int history_add(History *history, const char *value) {
  char *to_add = calloc(strlen(value) + 1, sizeof(char));
  strcpy(to_add, value);
  if (history->size < history->length) {
    history->history[history->index] = to_add;
    history->size++;
  } else {
    free(history->history[history->index]);
    history->history[history->index] = to_add;
  }
  history->index++;
  if (history->index >= history->length) {
    history->index = 0;
  }
  return 1;
}

void history_print(History *history) {
  // int current_index = history->index;
  for (int i = 0; i < history->size; i++) {
    // printf("%d: %s\n", i + 1,
    //        history->history[(current_index + i) % history->size]);
    printf("%d: %s", i + 1, history_get(history, i));
  }
}

char *history_get(History *history, int index) {
  if (index > history->size) {
    printf("history_get(): Index out of bounds, index %d > size %d\n", index,
           history->size);
  } else if (index < 0) {
    printf("history_get(): Index must be a positive int %d\n", index);
  }

  int location = (index + history->index + history->size) % history->size;
  return history->history[location];
}

void history_execute(History *history, int index, char **PATH,
                     AliasArray *alias_array) {
  char *value = history_get(history, index);
  char **temp_array = tokenize_2(value, "ws");
  int num_args = count_num_args(temp_array);
  char *program_path = is_program(temp_array[0], PATH);
  history_add(history, value);
  if (program_path != NULL) {
    execute_program(program_path, temp_array);
  } else if (is_command(temp_array, history, num_args, PATH,
                        alias_array)) { // checks and runs if it's a command
  } else {
    printf("smplsh: command not found: %s\n", temp_array[0]);
  }

  free_tokenize(temp_array);
  free(program_path);
}

char *get_history_path(void) {
  char *home = getenv("HOME");
  char *hist_file = "/.hist_list";

  char *hist_path = malloc(strlen(home) + strlen(hist_file) + 1);
  strcpy(hist_path, home);
  strcat(hist_path, hist_file);
  return hist_path;
}

void history_save(History *history) {
  char *hist_path = get_history_path();
  FILE *file = fopen(hist_path, "w");

  // put in validation here
  if (!file) {
    free(hist_path);
    return;
  }

  for (int i = 0; i < history->size; i++) {
    fprintf(file, "%s", history_get(history, i));
  }
  fclose(file);
  free(hist_path);
}

void history_load(History *history) {
  char *hist_path = get_history_path();
  FILE *file = fopen(hist_path, "r");

  if (!file) {
    free(hist_path);
    return;
  }

  char buff[MAX_INPUT] = {0};

  while (fgets(buff, MAX_INPUT, file)) {
    history_add(history, buff);
  }
  fclose(file);
  free(hist_path);
}
