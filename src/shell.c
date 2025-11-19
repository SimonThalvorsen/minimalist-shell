#include "../include/shell.h"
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
  printf("$");
  char resp[SHELL_INPUT_MAX];
  if (fgets(resp, SHELL_INPUT_MAX, stdin) == NULL) {
    printf("Exiting... EOF / CTRL+D");
    exit(0);
  }

  char **args = shell_parse_line(resp);
  int num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;

  if (args[0] && strcmp(args[0], "exit") == 0) {
    free_tokens(args);
    exit(EXIT_SUCCESS);
  }
  if (num_args>1 && strcmp(args[1], "Hei") == 0) {
    printf("HEI GUTT\n");
  }
  if (num_args>1 && (strcmp(args[0], "Hei") == 0) && (strcmp(args[1], "kjekken!")) == 0) {
    printf("Hei QT3.14\n");
  }
}

int main(void) {
  while (1) {
    shell_loop();
  }
  return 0;
}
