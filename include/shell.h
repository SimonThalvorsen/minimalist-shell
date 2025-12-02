#ifndef SHELL_H
#define SHELL_H

#include <unistd.h>
#define SHELL_INPUT_MAX 1024

struct Job {
  pid_t pid;
  int ret_code;
	int status;
	int id;
	struct Job *next;
	struct Job *prev;
};

struct Jobs {
	struct Job *head;
	struct Job *tail;
	int len;
};

char **shell_parse_line(char *line);

void shell_free_tokens(char **tokens);

#endif
