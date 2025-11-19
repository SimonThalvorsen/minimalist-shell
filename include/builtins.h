#ifndef BUILTINS_H
#define BUILTINS_H

int builtin_is(const char *cmd);

int builtin_execute(char **args);

int builtin_cd(char **args);
int builtin_pwd(char **args);
int builtin_ls(char **args);

#endif

