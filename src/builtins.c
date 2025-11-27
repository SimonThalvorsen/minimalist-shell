#include "../include/builtins.h"
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int builtin_cd(char **args);
static int builtin_pwd(void);
static int builtin_ls(char **args);

/**
 * builtin_is - Determines if the given command is a built-in shell command
 * @cmd: The command string to check
 *
 * Return: enum builtin_cmd value corresponding to the command, or BUILTIN_NONE
 */
enum builtin_cmd builtin_is(const char *cmd) {
  if (strcmp(cmd, "exit") == 0)
    return BUILTIN_EXIT;
  if (strcmp(cmd, "ls") == 0)
    return BUILTIN_LS;

  if (strcmp(cmd, "cd") == 0)
    return BUILTIN_CD;

  if (strcmp(cmd, "pwd") == 0)
    return BUILTIN_PWD;

  if (strcmp(cmd, "$?") == 0)
    return BUILTIN_EXCODE;
  return BUILTIN_NONE;
}

/**
 * builtin_execute - Executes a built-in command
 * @cmd: The builtin command enum type to execute
 * @args: Array of arguments for the command
 *
 * Return: Exit status of the command
 */
int builtin_execute(enum builtin_cmd cmd, char **args) {
  switch (cmd) {
  case BUILTIN_CD:
    return builtin_cd(args);
  case BUILTIN_PWD:
    return builtin_pwd();
  case BUILTIN_LS:
    return builtin_ls(args);
  default:
    return 1;
  }
}

/**
 * builtin_cd - Changes the current working directory
 * @args: Array of arguments where args[1] is the target directory
 *
 * Return: 0 on success, 1 on failure
 */
static int builtin_cd(char **args) {
  char *path = ".";
  int num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (num_args > 1)
    path = args[1];

  if (chdir(path)) {
    printf("cd: The directory “%s” does not exist.\n", path);
    return 1;
  }
  return 0;
}

/**
 * builtin_pwd - Prints the current working directory
 *
 * Return: 0 on success, 1 on failure
 */
static int builtin_pwd() {
  char cwd[PATH_MAX];
  if (getcwd(cwd, sizeof(cwd))) {
    printf("%s\n", cwd);
  } else {
    perror("getcwd() error");
    return 1;
  }
  return 0;
}

/**
 * builtin_ls - Lists contents of a directory
 * @args: Array of arguments where args[1] is the target directory (optional)
 *
 * Directories are printed in blue, files in default color.
 *
 * Return: 0 on success, 1 on failure
 */

static int builtin_ls(char **args) {
  struct dirent const *de;
  char *path = ".";
  int num_args = 0;
  for (; args[num_args] != NULL; num_args++)
    ;
  if (num_args > 1)
    path = args[1];

  DIR *dr = opendir(path);

  if (dr == NULL) {
    printf("\"%s\": No such file or directory exists.\n", path);
    return 1;
  }

  while ((de = readdir(dr)) != NULL) {
    (de->d_type == 4) ? // type DIR, use globally defined, missing import TODO
        printf("\033[0;34m%s\033[0m\n", de->d_name) // Colour blue
                      : printf("%s\n", de->d_name);
  }

  closedir(dr);
  return 0;
}
