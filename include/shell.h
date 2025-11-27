#ifndef SHELL_H
#define SHELL_H

#define SHELL_INPUT_MAX 1024


char **shell_parse_line(char *line);

void shell_free_tokens(char **tokens);

#endif
