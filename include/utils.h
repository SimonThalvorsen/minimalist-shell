#ifndef UTILS_H
#define UTILS_H

char *_strdup(const char *s);
char **shell_parse_line(char *line);
void free_tokens(char **tokens);

#endif
