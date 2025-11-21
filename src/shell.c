#include "../include/shell.h"
#include "../include/builtins.h"
#include "../include/utils.h"
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

void shell_execute(char **args) {
  int num_args;

  num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (!num_args)
    return;

  pid_t pid = fork();
}

void shell_loop() {
  char resp[SHELL_INPUT_MAX];
  char **args;
  enum builtin_cmd to_run;
  int num_args;

  while (1) {
    num_args = 0;

    printf("$");
		fflush(stdout);

    if (fgets(resp, SHELL_INPUT_MAX, stdin) == NULL) {
      return;
    }

    args = shell_parse_line(resp);
    num_args = 0;
    for (; args[num_args] != NULL; num_args++)
      ;
    if (!num_args)
      continue;

    to_run = builtin_is(args[0]);
    if (to_run == BUILTIN_EXIT) {
      free_tokens(args);
			printf("EOF / CTRL+D\n");
      return;
    }

    (to_run != BUILTIN_NONE) ? builtin_execute(to_run, args)
                             : shell_execute(args);

    free_tokens(args);
  }
}

int main(void) {
  shell_loop();
  printf("Exiting...");
  return 0;
}
