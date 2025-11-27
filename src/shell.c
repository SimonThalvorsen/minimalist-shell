#include "../include/shell.h"
#include "../include/builtins.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int shell_execute(char **args);
static void shell_loop();
int last_exit_code = 0;

/**
 * shell_execute - Runs a command in a child process
 * @args: Argument vector (null-terminated)
 *
 * Forks, execs the given command, waits for it to finish.
 *
 * Return: Exit code of command, or -1 on error
 */
static int shell_execute(char **args) {
  int num_args;
  pid_t pid;
  int status;
  int bg_proc;

  num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (!num_args)
    return -1;

  bg_proc = 0;
  if (strcmp(args[num_args - 1], "&") == 0) {
    free(args[num_args - 1]); // Update null-terminator
    args[num_args - 1] = NULL;
    bg_proc = 1;
  }

  pid = fork();
  if (pid == 0) { // Child

    if (execvp(args[0], args) == -1) {
      perror("execvp");
    }
    exit(1);
  } else if (pid > 0) {

    if (!bg_proc) {
      waitpid(pid, &status, 0);
      return WEXITSTATUS(status);
    } else {
      return 0;
    }

  } else {
    perror("fork");
    return -1;
  }
  return 0;
}

/**
 * shell_loop - Main REPL loop of the shell
 *
 * Reads input, tokenizes, handles builtins, or executes commands.
 * Updates last_exit_code and exits on EOF or "exit".
 *
 * Return: void
 */
static void shell_loop() {
  char resp[SHELL_INPUT_MAX];
  enum builtin_cmd to_run;

  while (1) {
    int num_args;
    char **args;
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

/**
 * main: Entry point of the shell
 *
 * Starts the REPL loop and prints exit message on return.
 *
 * Return: Always 0
 */
int main(void) {
  shell_loop();
  printf("Exiting...\n");
  return 0;
}
