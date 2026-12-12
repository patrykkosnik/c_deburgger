#ifndef STR_HELP_H
#define STR_HELP_H

#include <stdbool.h>

bool is_prefix(const char *str, const char *prefix);
char **split(const char *str, const char *delimiter);
void free_split(char **arr);

#endif
