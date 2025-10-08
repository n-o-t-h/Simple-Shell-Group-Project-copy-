#define MAX_ALIAS 10

typedef struct aliasArray {
  char *name;
  char *command;
  char *additional;
} AliasArray[MAX_ALIAS];

AliasArray *create_alias_array(void); //start up

void print_alias(AliasArray *alias_array);

int is_alias(const char *token, AliasArray *alias_array);

int is_aliasCommand(const char *token, AliasArray *alias_array);

void add_alias(char **token_array, int num_args, AliasArray *alias_array);

void delete_alias(const char *token, AliasArray *alias_array);

void free_alias_array(AliasArray *alias_array);

char **if_alias_then_swap(char **token_array, AliasArray *alias_array);

void load_alias(AliasArray *alias_array);

void save_alias(AliasArray *alias_array);
