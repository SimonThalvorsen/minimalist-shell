#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * _strdup - Duplicates a string
 * @s: The string to duplicate
 *
 * Allocates memory and copies the contents of the input string.
 * Exits with failure if memory allocation fails.
 *
 * Return: Pointer to newly allocated string
 */
static char *_strdup(const char *s) {
  char *copy = malloc(strlen(s) + 1);
  if (!copy) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }
  strcpy(copy, s);
  return copy;
}

/**
 * shell_parse_line - Parses a line of input into tokens
 * @line: The input line to parse
 *
 * Splits the input line on spaces and tabs, removes trailing newline.
 * Returns a dynamically allocated null-terminated array of token strings.
 *
 * Return: Array of parsed token strings
 */
char **shell_parse_line(char *line) {
  line[strcspn(line, "\n")] = 0;

  int bufsz = 64;
  int pos = 0;

  char **tokens = malloc(bufsz * sizeof(char *));
  if (!tokens) {
    perror(strerror(errno));
    exit(EXIT_FAILURE);
  }

  char const *token;
  token = strtok(line, " \t");
  while (token != NULL) {
    tokens[pos++] = _strdup(token);
    token = strtok(NULL, " \t");
  }
  tokens[pos] = NULL;

  return tokens;
}

/**
 * free_tokens - Frees a token array
 * @tokens: The null-terminated token array to free
 *
 * Frees all strings in the token array and the array itself.
 *
 * Return: void
 */
void free_tokens(char **tokens) {
  for (int i = 0; tokens[i] != NULL; i++) {
    free(tokens[i]);
  }
  free(tokens);
}
