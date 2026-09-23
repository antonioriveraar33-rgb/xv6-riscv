#include "kernel/types.h"
#include "kernel/pstat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(2, "usage: time command [args ...]\n");
    exit(1);
  }

  int start_time = uptime();

  int pid = fork();
  if (pid < 0) {
    fprintf(2, "time: fork failed\n");
    exit(1);
  }

  // Child runs the command
  if (pid == 0) {
    exec(argv[1], &argv[1]);
    fprintf(2, "time: exec %s failed\n", argv[1]);
    exit(1);
  }

  int status = 0;
  struct rusage usage;

  if (wait2(&status, &usage) < 0) {
    fprintf(2, "time: wait2 failed\n");
    exit(1);
  }

  int end_time = uptime();
  int elapsed = end_time - start_time;
  int percent = (elapsed > 0) ? (usage.cputime * 100 / elapsed) : 0;

  printf("elapsed time: %d ticks, cpu time: %d ticks, %d%% CPU\n",
         elapsed, usage.cputime, percent);

  exit(status);
}
