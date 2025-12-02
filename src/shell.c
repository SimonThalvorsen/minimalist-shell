#define _DEFAULT_SOURCE
#include "../include/shell.h"
#include "../include/builtins.h"
#include "../include/utils.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int shell_execute(char **args);
static void shell_loop();

int last_exit_code = 0;
int dead_procs = 0;

struct Jobs *jobs;

/**
 * sigchld_handler - Signal handler for SIGCHLD
 * Called when a child process exits
 */
static void sigchld_handler() {
  int status;
  pid_t pid;
  struct Job *j;

  while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
    j = jobs->head;

    while (j != NULL) {
      if (j->pid == pid && j->status == 0) {
        j->ret_code = WEXITSTATUS(status);
        j->status = 1;
        printf("\nJob [%d] (PID %d) finished with exit code: %d\n", j->id,
               j->pid, j->ret_code);
        jobs->len--;
        dead_procs++;
        fflush(stdout);
        printf("$");
        fflush(stdout);
        break;
      }
      j = j->next;
    }
  }
}

/**
 * setup_signal_handlers - Registers signal handlers
 */
static void setup_signal_handlers(void) {
  struct sigaction sa;

  memset(&sa, 0, sizeof(sa));
  sa.sa_handler = sigchld_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART; // Restart interrupted syscalls

  if (sigaction(SIGCHLD, &sa, NULL) == -1) {
    perror("sigaction");
    exit(1);
  }
}

/**
 * shell_execute - Runs a command in a child process
 * @args: Argument vector (null-terminated)
 *
 * Forks, execs the given command. If bg_proc is true, doesn't wait.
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
    free(args[num_args - 1]);
    args[num_args - 1] = NULL;
    bg_proc = 1;
  }

  pid = fork();
  if (pid == 0) {
    if (execvp(args[0], args) == -1) {
      perror(strerror(errno));
      exit(1);
    }
    exit(1);
  } else if (pid > 0) {
    if (!bg_proc) {
      waitpid(pid, &status, 0);
      return WEXITSTATUS(status);
    } else {
      // Block SIG while modifying job list
      sigset_t mask, oldmask;
      sigemptyset(&mask);
      sigaddset(&mask, SIGCHLD);
      sigprocmask(SIG_BLOCK, &mask, &oldmask);

      // Update joblist
      struct Job *new = malloc(sizeof(struct Job));
      if (!new) {
        perror("malloc new job failed\n");
        return -1;
      }

      struct Job *j;
      if (jobs->len != 0) {
        j = jobs->tail;

        j->next = new;
        new->prev = j;
        new->next = NULL;
        new->id = new->prev->id + 1;
        jobs->tail = new;
      } else {
        jobs->head = new;
        jobs->tail = new;
        new->id = 0;
        new->next = NULL;
        new->prev = NULL;
      }

      new->pid = pid;
      new->ret_code = 0;
      new->status = 0;
      printf("Background job [%d] started (PID %d)\n", new->id, new->pid);
      jobs->len++;

      // Unblock SIG
      sigprocmask(SIG_SETMASK, &oldmask, NULL);
      return 0;
    }
  } else {
    perror(strerror(errno));
    return -1;
  }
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

    // Purge dead bg procs
    if (dead_procs) {
      struct Job *j = jobs->head;
      while (j) {
        printf("STATUS: %d, ID: %d\n", j->status, j->id);
        struct Job *tmp = j;
        if (j->status == 1) {
          printf("REMOVE DEAD BG\n");
          if (j->prev)
            j->prev->next = j->next;
          if (j->next)
            j->next->prev = j->prev;

          free(tmp);
        }
        j = j->next;
      }
      printf("DONE REMOVING NOW DO RESET COUNT\n");
      dead_procs = 0;
    }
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
  // Setup
  setup_signal_handlers();
  jobs = malloc(sizeof(struct Jobs));
  if (!jobs) {
    perror("malloc jobs failed");
    exit(1);
  }
  jobs->head = NULL;
  jobs->tail = jobs->head;
  jobs->len = 0;

  shell_loop();

  // Cleanup
  struct Job *j = jobs->head;
  while (j) {
    struct Job *tmp = j;
    j = j->next;
    if (j->status == 0) // 0 = STATUS active
      kill(j->pid, SIGKILL);
    free(tmp);
  }
  free(jobs);
  printf("Exiting...\n");
  return 0;
}
