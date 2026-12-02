#include <stdio.h>

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
      failures++;                                                              \
    }                                                                          \
  } while (0)

static int failures = 0;

static void test_sanity(void) { CHECK(1 + 1 == 2); }

int main(void) {
  test_sanity();
  return failures ? 1 : 0;
}
