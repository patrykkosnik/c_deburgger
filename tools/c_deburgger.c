#include <editline/readline.h>
#include <histedit.h>
#include <lib_c_deburgger/process.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <util/str_help.h>

static void print_stop_reason(Process *process, StopReason reason);
static void usage(const char *prog);
static void handle_command(Process *process, const char *line);
static Process *attach(int argc, char **argv);
static void main_loop(Process *process);

int main(int argc, char **argv) {
  if (argc == 1) {
    usage(argv[0]);
    return -1;
  }
  Process *process = attach(argc, argv);
  main_loop(process);
}

void main_loop(Process *process) {
  char *line = NULL;
  while ((line = readline("c_deburgger> ")) != NULL) {
    const char *line_str = NULL;
    if (line[0] == '\0') {
      if (history_length > 0)
        line_str = history_list()[history_length - 1]->line;
    } else {
      line_str = line;
      add_history(line);
    }
    if (line_str != NULL) {
      if (line_str[0] != '\0')
        handle_command(process, line_str);
    }
  }
  free(line);
}

Process *attach(int argc, char **argv) {
  pid_t pid = 0;
  int flag_check = strcmp(argv[1], "-p");

  if (argc == 3 && flag_check == 0) {
    pid = (pid_t)strtol(argv[2], NULL, 10);
    return process_attach(pid);
  } else {
    char *program_path = argv[1];
    return process_launch(program_path);
  }
}

void handle_command(Process *process, const char *line) {
  char *delimiter = " ";
  char **args = split(line, delimiter);
  char *command = args[0];
  if (is_prefix(command, "continue")) {
    process_resume(process);
    StopReason reason = sreason_wait_on_signal(process);
    print_stop_reason(process, reason);
  } else {
    perror("Unknown command\n");
  }
  free_split(args);
}

void print_stop_reason(Process *process, StopReason reason) {
  printf("Process %d ", (int)process_pid(process));

  const char *sig = NULL;
  switch (reason.reason) {
  case EXITED:
    printf("exited with status %d", (int)reason.info);
    break;
  case TERMINATED:
    sig = sigabbrev_np(reason.info);
    printf("terminated with signal %s", sig ? sig : "?");
    break;
  case STOPPED:
    sig = sigabbrev_np(reason.info);
    printf("stopped with signal %s", sig ? sig : "?");
    break;
  default:
    printf("in unknown state");
    break;
  }

  putchar('\n');
  fflush(stdout);
}

void usage(const char *prog) {
  fprintf(
      stderr,
      "Usage: %s <path>\n"
      "       %s -p <pid>\n"
      "Run and debug the program at <path>, or attach to a running process.\n"
      "\n"
      "  <path>     path to the executable\n"
      "  -p <pid>   attach to the running process with this PID\n"
      "\n"
      "Examples:\n"
      "  %s /bin/ls\n"
      "  %s -p 1234\n",
      prog, prog, prog, prog);
}
