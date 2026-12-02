#include <stdio.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/user.h>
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
    ptrace(PTRACE_TRACEME, 0, NULL, NULL);
    execv(argv[1], &argv[1]);
    perror("Failed to execute");
    _exit(127);
  }
  int status;
  struct user_regs_struct regs;

  if (waitpid(child, &status, 0) == -1) {
    perror("waitpid");
    return 1;
  };
  while (WIFSTOPPED(status)) {
    if (ptrace(PTRACE_GETREGS, child, NULL, &regs) == -1) {
      perror("ptrace(PTRACE_GETREGS)");
      break;
    }
    printf("syscall %llu(0x%llx, 0x%llx, 0x%llx)\n", regs.orig_rax, regs.rdi,
           regs.rsi, regs.rdx);

    if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) == -1) {
      perror("ptrace(PTRACE_SYSCALL)");
      break;
    }
    if (waitpid(child, &status, 0) == -1) {
      perror("waitpid");
      break;
    }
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
