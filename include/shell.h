#ifndef SHELL_H
#define SHELL_H

#define SHELL_INPUT_MAX 1024

void shell_loop(void);

void shell_execute(char **args);

char **shell_parse_line(char *line);

void shell_free_tokens(char **tokens);

#endif
