#define MAX_INPUT 600

// char **tokenize(char *str);

void free_tokenize(char **token_array);

void clear_buff(char *buff);

char **tokenize_2(char *string, const char *flag);

int check_input_length(char *buff);

int is_operator(char cha);

int is_whitespace(char cha);

int count_num_args(char **token_array);
