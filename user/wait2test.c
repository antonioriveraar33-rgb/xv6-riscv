#include "kernel/types.h"
#include "kernel/pstat.h"
#include "user/user.h"

int main(void) {
  int status = -1;
  struct rusage usage;

  int pid = fork();
  if (pid < 0) {
    fprintf(2, "fork failed\n");
    exit(1);
  }

  // Child process
  if (pid == 0) {
    pause(10);
    exit(7);
  }

  // Parent waits for child
  int child_pid = wait2(&status, &usage);
  if (child_pid < 0) {
    fprintf(2, "wait2 failed\n");
    exit(1);
  }

  printf("Child PID: %d\n", child_pid);
  printf("Exit status: %d\n", status);
  printf("CPU time: %d ticks\n", usage.cputime);

  exit(0);
}
