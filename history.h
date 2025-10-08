#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif
#define MAX_LOCAL_HIST 20

typedef struct {
  char **history;
  int size;
  int index;
  int length;
} History;

History create_history(void);

void free_history(History *history);

int history_add(History *history, const char *value);

void history_print(History *history);

char *history_get(History *history, int index);

int is_history(const char *token);

void history_execute(History *history, int index, char **PATH,
                     AliasArray *alias_array);

void history_save(History *history);

void history_load(History *history);
