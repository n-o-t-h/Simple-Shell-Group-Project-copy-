#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef INPUT
#define INPUT
#include "input.h"
#endif

/*
Takes in a character

returns 0 if the character is not whitespace character
returns 1 if the character is a whitespace character
*/
int is_whitespace(char cha) {
  if (cha == ' ' || cha == '\t' || cha == '\n') {
    return 1;
  } else
    return 0;
}

int is_operator(char cha) {
  if (cha == '|' || cha == '>' || cha == '<' || cha == '&' || cha == ';') {
    return 1;
  } else
    return 0;
}

/*
Frees each token stored in the token_array then frees itself
*/
void free_tokenize(char **token_array) {
  int i = 0;
  while (token_array[i] != NULL) {
    free(token_array[i]);
    token_array[i] = NULL;
    i++;
  }
  free(token_array);
  token_array = NULL;
}

/*
Takes in a input buffer.
Loop Thorough the buffer and reset them to NULL
Then set the first element to EOF to be able to handle <CTRL-D> inputs
*/
void clear_buff(char *buff) {
  for (int i = 0; i <= MAX_INPUT; i++) {
    buff[i] = 0;
  }
}

/*
TOKENIZE REWRITE
*/

/*
Takes in an input string and a start and end value
start and end cannot be equal or be larger than the length of the string
start cannot be larger than end

returns a malloc'd pointer to a new string copied from start to end-1
*/
char *make_token(char *str, int start, int end) {
  if (start == end || start > end) {
    char *token = calloc(42, sizeof(char));
    strcpy(token, "ERROR: You screwed up during tokenization");
    return token;
  }
  // Creates memory in the heap big enough to store from the start to the end +
  // NULL byte
  char *token = calloc(end - start + 1, sizeof(char));

  // Loops through for (end - start) characters
  // +j is needed in condition due to start increasing each loop
  int i = start;
  for (int j = 0; j < (end - start); j++) {
    token[j] = str[i];
    i++;
  }
  return token;
}

/*
Takes in a pointer to the token array destination, a string to tokenize, and a
start index of the string. Tokenizes the string spliting at characters defined
by the is_whitespace and is_operator function.

input string must be NULL terminated
*/
void tokenize_word(char **tokens_dest, char *string, int start) {
  int end = start;
  int index = 0;
  while (string[end] != '\0') {
    if (is_operator(string[end]) && start == end) {
      end++;
      tokens_dest[index] = make_token(string, start, end);
      index++;
    } else if (!is_whitespace(string[end]) && !is_operator(string[end])) {
      end++;
      continue;
    } else {
      tokens_dest[index] = make_token(string, start, end);
      index++;
    }

    while (is_whitespace(string[end])) {
      end++;
    }
    start = end;
  }
  if (start != end) {
    tokens_dest[index] = make_token(string, start, end);
    index++;
  }
}

/*
Takes in a pointer to the token array destination, a string to tokenize, and a
start index of the string Tokenizes the string spliting at colons (:) and
newlines

input string must be NULL terminated
*/
void tokenize_path(char **tokens_dest, char *string, int start) {
  int end = start;
  int index = 0;
  while (string[end] != '\0') {
    if (string[end] != ':') {
      end++;
    } else {

      tokens_dest[index] = make_token(string, start, end);
      index++;
      while (string[end] == ':') {
        end++;
      }
      start = end;
    }
  }
  if (start != end) {
    tokens_dest[index] = make_token(string, start, end);
    index++;
  }
}

void tokenize_word_2(char **tokens_dest, char *string, int start);

/*
Rewrite of the tokenize function to allow for modularity of splitting
characters Takes in a NULL terminated input string and a "flag" that will
decide how the string is tokenized

returns a malloc'd array of pointers to NULL terminated strings
free_tokenize function should be used to free after use
 */
char **tokenize_2(char *string, const char *flag) {
  int start = 0;

  // Input buffer will not be changed when <Ctrl-D> has been entered
  // If this is the case we catch it here an add a token of <Ctrl-D> instead
  if (string[start] == '\0') {
    char **token_array = calloc((MAX_INPUT / 2) + 1, sizeof(char *));
    char *token = calloc(9, sizeof(char));
    if (token != NULL) {
      strcpy(token, "<Ctrl-D>");
    }
    token_array[0] = token;
    return token_array;
  }

  // Allows the prompt to loop when no tokens have bee entered
  if (string[start] == '\n') {
    return NULL;
  }

  // Skip the leading whitespace at the start of a input
  while (is_whitespace(string[start])) {
    //printf(" - maybe skipped");
    start++;
  }

  // Tokenize with whitespace
  if (!strcmp(flag, "ws")) {
    char **token_array = calloc((MAX_INPUT / 2) + 1, sizeof(char *));
    if (!token_array) {
      return NULL;
    }
    tokenize_word_2(token_array, string, start);
    if (token_array[0] == NULL) {
      return NULL;
    } else {
      return token_array;
    }

    // Tokenize with colon (:)
  } else if (!strcmp(flag, ":")) {
    char **token_array = calloc((MAX_INPUT / 2) + 1, sizeof(char *));
    if (!token_array) {
      return NULL;
    }
    tokenize_path(token_array, string, start);
    if (token_array[0] == NULL) {
      return NULL;
    } else {
      return token_array;
    }
  }

  // If we are here no flags match and something has went wrong
  return NULL;
}

/*
Takes in a pointer to the token array destination, a string to tokenize, and a
start index of the string. Tokenizes the string spliting at characters defined
by the is_whitespace function.

The produced token array will include characters defined by the is_operator
function

input string must be NULL terminated
*/
void tokenize_word_2(char **tokens_dest, char *string, int start) {
  int end = start;
  int index = 0;
  while (string[end] != '\0') {
    if (!is_whitespace(string[end]) && !is_operator(string[end])) {
      end++;
      continue;
    } else {
      tokens_dest[index] = make_token(string, start, end);
      index++;
    }

    while (is_whitespace(string[end]) || is_operator(string[end])) {
      end++;
    }
    start = end;
  }
  if (start != end) {
    tokens_dest[index] = make_token(string, start, end);
    index++;
  }
}

int count_num_args(char **token_array) {
  int num_args = 0;
  int i = 1;
  while (token_array[i]) {
    num_args++;
    i++;
  }
  return num_args;
}
