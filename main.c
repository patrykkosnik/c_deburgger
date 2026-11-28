#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

static void usage(const char *prog);

int main(int argc, char **argv) {
  if (argc < 2) {
    usage(argv[0]);
    exit(EXIT_FAILURE);
  }
  pid_t child = fork();
  if (child < 0) {
    perror("Failed to fork");
    exit(EXIT_FAILURE);
  } else if (child == 0) {
    execv(argv[1], &argv[1]);
    perror("Failed to execute");
    _exit(127);
  } else {
    wait(NULL);
  }
  return 0;
}

static void usage(const char *prog) {
  fprintf(stderr,
          "Usage: %s <path> [args...]\n"
          "Run and debug the program at <path>.\n"
          "\n"
          "  <path>     path to the executable\n"
          "  [args...]  arguments passed to the program\n"
          "\n"
          "Example:\n"
          "  %s /bin/ls -lah\n",
          prog, prog);
}
