#ifndef ERROR_H
#define ERROR_H

#include <errno.h>
#include <stdio.h>
#include <string.h>

#define CHECK(X)                                                               \
  ({                                                                           \
    int __val = (X);                                                           \
    (__val == -1 ? ({                                                          \
      fprintf(stderr, "ERROR (" __FILE__ ":%d) -- %s\n", __LINE__,             \
              strerror(errno));                                                \
      exit(-1);                                                                \
      -1;                                                                      \
    })                                                                         \
                 : __val);                                                     \
  })

#define SOFT_CHECK(X)                                                          \
  ({                                                                           \
    int __val = (X);                                                           \
    (__val == -1 ? ({                                                          \
      fprintf(stderr, "ERROR (" __FILE__ ":%d) -- %s\n", __LINE__,             \
              strerror(errno));                                                \
      -1;                                                                      \
    })                                                                         \
                 : __val);                                                     \
  })

#define CHECK_IN_CHILD(X)                                                      \
  ({                                                                           \
    int __val = (X);                                                           \
    (__val == -1 ? ({                                                          \
      fprintf(stderr, "ERROR (" __FILE__ ":%d) -- %s\n", __LINE__,             \
              strerror(errno));                                                \
      _exit(-1);                                                               \
      -1;                                                                      \
    })                                                                         \
                 : __val);                                                     \
  })

#endif
