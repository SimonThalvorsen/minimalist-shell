#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *_strdup(const char *s) {
    char *copy = malloc(strlen(s) + 1);
    if (!copy) {
        fprintf(stderr, "Allocation error\n");
        exit(EXIT_FAILURE);
    }
    strcpy(copy, s);
    return copy;
}

