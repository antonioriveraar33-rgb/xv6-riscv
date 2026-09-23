#include "kernel/types.h"
#include "kernel/pstat.h"
#include "user/user.h"

int
main(void)
{
  int status = -1;
  struct rusage usage;

  int pid = fork();
  if (pid < 0) {
    fprintf(2, "fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    // Burn some CPU cycles to record usage
    volatile unsigned long dummy = 0;
    for (unsigned long i = 0; i < 100000000UL; i++) {
      dummy += i;
    }
    if (dummy == 0) {
      fprintf(2, "Unexpected calculation result\n");
      exit(1);
    }
    exit(7);
  }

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
