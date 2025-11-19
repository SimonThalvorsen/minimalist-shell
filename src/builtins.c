#include "../include/builtins.h"
#include <string.h>

int builtin_is(const char *cmd) {
  if (strcmp(cmd, "ls") == 0) {
    return 1;
  }

  return -1;
}
