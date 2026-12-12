#ifndef PROCESS_H
#define PROCESS_H

#include <stdbool.h>
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>

enum ProcessState { STOPPED, RUNNING, EXITED, TERMINATED };
typedef struct Process Process;
typedef struct StopReason {
  enum ProcessState reason;
  uint8_t info;
} StopReason;

Process *process_create(pid_t pid, bool terminate_at_end);
Process *process_launch(char *path);
Process *process_attach(pid_t pid);
void process_destroy(Process *process);
void process_kill(Process *process);
void process_resume(Process *process);
pid_t process_pid(Process *process);
StopReason sreason_create(int wait_status);
StopReason sreason_wait_on_signal(Process *process);
#endif
