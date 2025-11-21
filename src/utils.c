#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *_strdup(const char *s) {
  char *copy = malloc(strlen(s) + 1);
  if (!copy) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  strcpy(copy, s);
  return copy;
}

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
