#include "../include/shell.h"
#include "../include/builtins.h"
#include "../include/utils.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **shell_parse_line(char *line) {
  line[strcspn(line, "\n")] = 0;

  int bufsz = 64;
  int pos = 0;

  char **tokens = malloc(bufsz * sizeof(char *));
  if (!tokens) {
    strerror(errno);
    exit(EXIT_FAILURE);
  }

  char *token = strtok(line, " \t");
  while (token != NULL) {
    tokens[pos++] = _strdup(token);
    token = strtok(NULL, " \t");
  }
  tokens[pos] = NULL;

  return tokens;
}

void free_tokens(char **tokens) {
  for (int i = 0; tokens[i] != NULL; i++) {
    free(tokens[i]);
  }
  free(tokens);
}



void shell_loop() {
  char resp[SHELL_INPUT_MAX];
  char **args;
  enum builtin_cmd to_run;
  int num_args = 0;

  printf("$");


  if (fgets(resp, SHELL_INPUT_MAX, stdin) == NULL) {
    printf("Exiting... EOF / CTRL+D");
    exit(0);  
  }

  args = shell_parse_line(resp);
  num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (!num_args)
    return;

	for (int i=0; i<num_args; ++i){
		printf("%s\n", args[i]);

	}
  to_run = builtin_is(args[0]);
  //
  builtin_execute(to_run, args);

  free_tokens(args);
}

int main(void) {
  while (1) {
    shell_loop();
  }
  return 0;
}
