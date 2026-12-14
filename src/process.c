#include <lib_c_deburgger/error.h>
#include <lib_c_deburgger/process.h>
#include <stdbool.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sysexits.h>
#include <unistd.h>
#include <util/arena.h>

static Arena *arena;

struct Process {
  pid_t pid;
  bool terminate_at_end;
  enum ProcessState state;
};

Process *process_create(pid_t pid, bool terminate_at_end) {
  if (arena == NULL) {
    arena = arena_alloc(MiB(4));
    if (arena == NULL)
      return NULL;
  }

  Process *proc = arena_push(arena, sizeof(Process), 1);
  if (proc == NULL)
    return NULL;

  *proc = (Process){.pid = pid, .terminate_at_end = terminate_at_end};

  return proc;
}

void process_destroy(Process *process) {
  if (process->pid != 0) {
    int status;

    if (process->state == RUNNING) {
      kill(process->pid, SIGSTOP);
      waitpid(process->pid, &status, 0);
    }
    ptrace(PTRACE_DETACH, process->pid, NULL, NULL);
    kill(process->pid, SIGCONT);
    if (process->terminate_at_end) {
      kill(process->pid, SIGKILL);
      waitpid(process->pid, &status, 0);
    }
    arena_pop(arena, sizeof(Process));
  }
}

Process *process_launch(char *path) {
  pid_t pid;
  CHECK(pid = fork());

  if (pid == 0) {
    CHECK_IN_CHILD(ptrace(PTRACE_TRACEME, 0, NULL, NULL));
    CHECK_IN_CHILD(execlp(path, path, NULL));
  }

  Process *proc = process_create(pid, true);
  if (proc == NULL) {
    perror("Failed to create process");
    CHECK(-1);
  }
  sreason_wait_on_signal(proc);
  return proc;
}
Process *process_attach(pid_t pid) {
  if (pid == 0) {
    perror("Invalid PID");
    CHECK(-1);
  }
  CHECK(ptrace(PTRACE_ATTACH, pid, NULL, NULL));

  Process *proc = process_create(pid, false);
  if (proc == NULL) {
    perror("Failed to create process");
    CHECK(-1);
  }
  sreason_wait_on_signal(proc);
  return proc;
}

pid_t process_pid(Process *process) { return process->pid; }

void process_resume(Process *process) {
  CHECK(ptrace(PTRACE_CONT, process->pid, NULL, NULL));
  process->state = RUNNING;
}

StopReason sreason_create(int wait_status) {
  enum ProcessState reason;
  uint8_t info;

  if (WIFEXITED(wait_status)) {
    reason = EXITED;
    info = WEXITSTATUS(wait_status);
  } else if (WIFSIGNALED(wait_status)) {
    reason = TERMINATED;
    info = WTERMSIG(wait_status);
  } else if (WIFSTOPPED(wait_status)) {
    reason = STOPPED;
    info = WSTOPSIG(wait_status);
  } else {
    reason = 0;
    info = -1;
  }
  StopReason stop_reason = {.reason = reason, .info = info};
  return stop_reason;
}

StopReason sreason_wait_on_signal(Process *process) {
  int wait_status;
  int options = 0;
  CHECK(waitpid(process->pid, &wait_status, options));
  StopReason reason = sreason_create(wait_status);
  process->state = reason.reason;
  return reason;
};
