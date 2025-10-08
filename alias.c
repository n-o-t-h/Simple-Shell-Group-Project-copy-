#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef ALIAS
#define ALIAS
#include "alias.h"
#endif
#include "commands.h"
#include "input.h"

#define MAX_ALIAS 10
AliasArray *create_alias_array(void){
  AliasArray *alias_array = calloc(MAX_ALIAS, sizeof(AliasArray));
  if (alias_array == NULL) {
    perror("Failed to allocate memory for alias array");
    return NULL;
  }
  return alias_array;
}

// Simply prints Alias_array, if none then print error message
void print_alias(AliasArray *alias_array) {
  int flag = 1;

  for (int i = 0; i < MAX_ALIAS; i++) {
    if (alias_array[i]->name != NULL) {
      flag = 0;
    }
  }

  if (flag) {
    printf("smplsh: alias command: alias list is empty\n");
  } else {
    for (int i = 0; i < MAX_ALIAS; i++) {
      if(alias_array[i]->name != NULL){
        printf("alias_array[%d]: '%s' with '%s", i, alias_array[i]->name,
        alias_array[i]->command);
        if (!strcmp(alias_array[i]->additional, "--empty--")){
          printf("'\n");
        } else {
          printf(" %s'\n", alias_array[i]->additional);
        }
      } else {
        printf("alias_array[%d]: --empty--\n", i);
      }
    }
  }
}

// Checks if token is an alias, if yes returns index, if no returns -1
int is_alias(const char *token, AliasArray *alias_array) {
  for (int i = 0; i < MAX_ALIAS; i++) {
    if (alias_array[i]->name != NULL && !strcmp(alias_array[i]->name, token))
      return i;
  }
  return -1;
}

int is_aliasCommand(const char *token, AliasArray *alias_array){
for (int i = 0; i < MAX_ALIAS; i++) {
    if (alias_array[i]->command != NULL && !strcmp(alias_array[i]->command, token))
      return i;
  }
  return -1;
}

void free_alias_array(AliasArray *alias_array) {

  for (int i = 0; i < MAX_ALIAS; i++) {
    free(alias_array[i]->name);
    free(alias_array[i]->command);
    free(alias_array[i]->additional);
    // printf("i: %d\n", i);
  }
  free(alias_array);
  alias_array = NULL;
}

// check if alias already exists, if not and there is space then adds new alias
void add_alias(char **token_array, int num_args, AliasArray *alias_array) {

  char tmpAdditional[MAX_INPUT];
  if (token_array[3] == NULL) {
    strcpy(tmpAdditional, "--empty--");
  } else {
    strcpy(tmpAdditional, token_array[3]);
    for (int j = 4; j <= num_args; j++) {
      strcat(tmpAdditional, " ");
      strcat(tmpAdditional, token_array[j]);
    }
  }


  // Check if alias command and additionals already exist, if yes overwrite
  int commandCheck = -1;
  for (int i = 0; i < MAX_ALIAS; i++) {
      if (alias_array[i]->command != NULL && strcmp(alias_array[i]->command, token_array[2]) == 0) {
          // Check additional
          if ((alias_array[i]->additional == NULL && strcmp(tmpAdditional, "--empty--") == 0) ||
              (alias_array[i]->additional != NULL && strcmp(tmpAdditional, alias_array[i]->additional) == 0)) {
              commandCheck = i;
              break; // Full match found
          }
      }
  }

  if (commandCheck != -1) {
      printf("Overwriting old alias name '%s' with new name '%s' for command '%s'",
            alias_array[commandCheck]->name, token_array[1], alias_array[commandCheck]->command);
      if (alias_array[commandCheck]->additional != NULL && 
          strcmp(alias_array[commandCheck]->additional, "--empty--") != 0) {
          printf(" %s", alias_array[commandCheck]->additional);
      }
      printf("\n");
      delete_alias(alias_array[commandCheck]->name, alias_array);
  }
  

  // Check if alias name already exist, if yes overwrite
  int index = is_alias(token_array[1], alias_array);
  if (index != -1) {
    printf("Overwriting alias '%s' and old command '%s", alias_array[index]->name, alias_array[index]->command);
    if (strcmp(alias_array[index]->additional, "--empty--")) printf(" %s", alias_array[index]->additional);
    printf("' with new command '%s", token_array[2]);
    if (strcmp(tmpAdditional, "--empty--")) printf(" %s", tmpAdditional);
    printf("'\n");
    
    free(alias_array[index]->command);
    alias_array[index]->command =
        calloc(strlen(token_array[2]) + 1, sizeof(char));
    strcpy(alias_array[index]->command, token_array[2]);

    free(alias_array[index]->additional);
    alias_array[index]->additional =
        calloc(strlen(tmpAdditional) + 1, sizeof(char));
    strcpy(alias_array[index]->additional, tmpAdditional);
    return;
  }



  // else check for space, if yes then add alias
  for (int i = 0; i < MAX_ALIAS; i++) {
    if (alias_array[i]->name == NULL) {
      alias_array[i]->name = calloc(strlen(token_array[1]) + 1, sizeof(char));
      alias_array[i]->command = calloc(strlen(token_array[2]) + 1, sizeof(char));
      alias_array[i]->additional = calloc(strlen(tmpAdditional) + 1, sizeof(char));

      strcpy(alias_array[i]->name, token_array[1]);

      strcpy(alias_array[i]->command, token_array[2]);

      strcpy(alias_array[i]->additional, tmpAdditional);

      if(commandCheck == -1) {
        printf("New alias added with name '%s' and command '%s",alias_array[i]->name, alias_array[i]->command);
        if (!strcmp(alias_array[i]->additional, "--empty--")){
          printf("'\n");
        } else {
          printf(" %s'\n", alias_array[i]->additional);
        }
      }
      return;
    }
  }
  printf("smplsh: alias command failed: too many aliasses currently stored\n");
  return;
}

// delets a specific alias
void delete_alias(const char *token, AliasArray *alias_array) {
  int index = is_alias(token, alias_array);
  // printf("index: %d\n", index);
  if (index != -1) {
    // printf("DEV: found alias with name '%s' and command '%s %s'\n",
    // alias_array[index]->name, alias_array[index]->command,
    // alias_array[index]->additional);
    free(alias_array[index]->name);
    alias_array[index]->name = NULL;
    free(alias_array[index]->command);
    alias_array[index]->command = NULL;
    free(alias_array[index]->additional);
    alias_array[index]->additional = NULL;
    // printf("DEV: after deletion alias name '%s' and command '%s %s'\n",
    // alias_array[index]->name, alias_array[index]->command,
    // alias_array[index]->additional);
  } else {
    printf("smplsh: deleting alias: no such alias exists\n");
  }
}


char **if_alias_then_swap(char **token_array, AliasArray *alias_array){
  // Checks if first token is an alias, if yes stores position
  int index = is_alias(token_array[0], alias_array);  
  if (index == -1){
    return token_array;
  }

  // Get length of token_array
  int original_len = 0;
  while (token_array[original_len] != NULL){
    original_len++;
  }

  // calculates length and creates temp array to copy from token_array
  int additional_nums;
  char **additional_array = NULL;

  if (alias_array[index]->additional != NULL && strcmp(alias_array[index]->additional,"--empty--")){
    additional_array = tokenize_2(alias_array[index]->additional, "ws");
    if (additional_array == NULL) {
      return NULL;
    }
    additional_nums = count_num_args(additional_array);
    // printf("-- additional should not be empty\n");
  } else {
    // ("-- additional should be empty --------------\n");
    additional_nums = -1;
  }
  
  // Traverse an array to print it's values ------
  // if (additional_array != NULL) {
  //   int tmpcounter = 0;
  //   while (additional_array[tmpcounter]){
  //     printf(" - additional array[%d]: %s\n", tmpcounter, additional_array[tmpcounter]);
  //     tmpcounter++;
  //   }
  // }


  int new_size = original_len + additional_nums;
  char **temp_tokens = malloc((new_size + 2) * sizeof(char *));                      
  if (temp_tokens == NULL){
      printf("smplsh: failed to malloc");
      return NULL;
  }

  // // Insert command as first token
  temp_tokens[0] = strdup(alias_array[index]->command);
  if (!temp_tokens[0]){
    perror("smplsh: swapping alias command");
    free(temp_tokens);
    return NULL;
  }
  
  // If additionals exists, add to temp_token
  int pos = 1;

  for (int i = 0; i <= additional_nums; i++) {
      temp_tokens[pos] = strdup((additional_array[i]));
      if (!temp_tokens[pos]) {
          perror("smplsh: swapping alais additionals");
          for (int j = 0 ;j < i;j++){
            free(temp_tokens[j]);
          }
          free(temp_tokens);
          for (int k = 0; k <= additional_nums; k++){
            free (additional_array[k]);
          }
          free(additional_array);
          return NULL;
      }
      pos++;
  }

  // free no longer needed arrays
  for(int i =1; i < original_len; i++){
    temp_tokens[pos++] = token_array[i];
  }
  temp_tokens[pos] = NULL;

  free(token_array[0]);
  free(token_array);
  
  for (int i = 0; i <= additional_nums; i++) {
    free(additional_array[i]);
  }

  if (additional_nums != -1) free(additional_array);

  return temp_tokens;
}

void load_alias(AliasArray *alias_array) {
  char input_buff[MAX_INPUT + 1] = {0};
  char **token_array;
  FILE *fptr;

  fptr = fopen(".aliases", "r");
  if (fptr == NULL) {
    printf("smplsh: loading aliases: file doesn't exist\n");
    return;
  }

  while (fgets(input_buff, MAX_INPUT, fptr)) {
    // Remove newline character
    input_buff[strcspn(input_buff, "\n")] = 0;

    token_array = tokenize_2(input_buff, "ws");
    if (token_array == NULL) {
      printf("Tokenization failed for line: %s\n", input_buff);
      continue;
    }

    // Count tokens
    int num_tokens = 0;
    while (token_array[num_tokens] != NULL) num_tokens++;
    // If theres enough arguments and they're valid
    if(num_tokens >= 2 && strcmp(token_array[1], "--empty--") && strcmp(token_array[0], "--empty--")
        && strcmp(token_array[1], "null") && strcmp(token_array[0], "null")){
      // Create new token array with "alias" as first element
      char **new_tokens = malloc((num_tokens + 2) * sizeof(char *));
      new_tokens[0] = "alias"; // Mock the 'alias' command
      for (int j = 0; j < num_tokens; j++) {
        new_tokens[j + 1] = token_array[j];
      }
      new_tokens[num_tokens + 1] = NULL;

      // Calculate num_args (number of tokens after "alias")
      int num_args = num_tokens;

      add_alias(new_tokens, num_args, alias_array);
    
      // Cleanup
      free(new_tokens);
    } 
    // Always clean up
    free_tokenize(token_array);
  }
  fclose(fptr);
  
}

void save_alias(AliasArray *alias_array){

  FILE *fptr;
  
  fptr = fopen(".aliases", "w");
  
  for (int i = 0; i < MAX_ALIAS ; i++){
    if(alias_array[i]->name!=NULL){

      char tmp[MAX_INPUT] = "";

      strcat(tmp,alias_array[i]->name);
      strcat(tmp, " ");
      strcat(tmp, alias_array[i]->command);
      strcat(tmp, " ");
      strcat(tmp, alias_array[i]->additional);
      fputs(tmp, fptr);
      fputs("\n", fptr);      

    }
  }
  
  fclose(fptr);
}
