#include "../include/shell.h"
#include "../include/builtins.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int last_exit_code = 0;

int shell_execute(char **args) {
  int num_args;
  pid_t pid;
  int status;

  num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (!num_args)
    return -1;

  pid = fork();
  if (pid == 0) { // Child
    if (execvp(args[0], args) == -1) {
      perror("execvp");
    }
    exit(1);
  } else if (pid > 0) {
    waitpid(pid, &status, 0);
    return WEXITSTATUS(status);
  } else {
    perror("fork");
    return -1;
  }
  return 0;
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
      printf("EOF / CTRL+D\n");
      return;
    }

    args = shell_parse_line(resp);
    num_args = 0;
    for (; args[num_args] != NULL; num_args++)
      ;
    if (!num_args) {
      free_tokens(args);
      continue;
    }

    to_run = builtin_is(args[0]);
    if (to_run == BUILTIN_EXIT) {
      free_tokens(args);
      return;
    }
    if (to_run == BUILTIN_EXCODE) {
      printf("exit code: %d\n", last_exit_code);
    } else {
      last_exit_code = (to_run != BUILTIN_NONE) ? builtin_execute(to_run, args)
                                                : shell_execute(args);
    }

    free_tokens(args);
  }
}

int main(void) {
  shell_loop();
  printf("Exiting...\n");
  return 0;
}
