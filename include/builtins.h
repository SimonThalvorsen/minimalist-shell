#ifndef BUILTINS_H
#define BUILTINS_H

#define PATH_MAX 256
enum builtin_cmd {
  BUILTIN_NONE,
  BUILTIN_CD,
  BUILTIN_PWD,
  BUILTIN_LS,
  BUILTIN_EXIT,
  BUILTIN_EXCODE
};

enum builtin_cmd builtin_is(const char *cmd);

int builtin_execute(enum builtin_cmd cmd, char **args);

int builtin_cd(char **args);
int builtin_pwd();
int builtin_ls(char **args);

#endif
