#include <stdlib.h>
#include <string.h>
#include <util/str_help.h>

bool is_prefix(const char *str, const char *prefix) {
  size_t prefix_len = strlen(prefix);

  return strncmp(str, prefix, prefix_len) == 0;
}

char **split(const char *str, const char *delimiter) {
  size_t capacity = 4;
  size_t count = 0;

  char *token;
  char *str_cpy = strdup(str);
  if (!str_cpy)
    return NULL;

  // Need it because strsep() moves the pointer and we need to
  // know where the block begins to free properly
  char *cursor = str_cpy;
  char **out = malloc(capacity * sizeof(char *));
  if (!out) {
    free(str_cpy);
    return NULL;
  }

  while ((token = strsep(&cursor, delimiter)) != NULL) {
    if (count + 1 == capacity) {
      capacity *= 2;
      char **tmp = realloc(out, capacity * sizeof(char *));
      if (!tmp) {
        free(out);
        free(str_cpy);
        return NULL;
      }
      out = tmp;
    }

    out[count++] = token;
  }
  out[count] = NULL;
  return out;
}

void free_split(char **arr) {
  if (!arr)
    return;
  free(arr[0]);
  free(arr);
}
