#include "kernel/types.h"
#include "user/user.h"

#define WORK 30000000UL

static void
worker(int priority, int startfd, int readyfd)
{
  char signal = 'R';
  volatile unsigned long result = 0;

  if (setpriority(priority) < 0) {
    printf("setpriority failed\n");
    exit(1);
  }

  // Tell the parent that this child is ready.
  if (write(readyfd, &signal, 1) != 1) {
    printf("Ready signal failed\n");
    exit(1);
  }

  close(readyfd);

  // Wait here until the parent releases us.
  if (read(startfd, &signal, 1) != 1) {
    printf("Start signal failed\n");
    exit(1);
  }

  close(startfd);

  printf("START: priority %d at tick %d\n", priority, uptime());

  // CPU-bound work.
  for (unsigned long i = 0; i < WORK; i++)
    result += i % 7;
  if (result == 0) {
    printf("Unexpected calculation result\n");
    exit(1);
  }
  printf("END: priority %d at tick %d\n", priority, uptime());

  exit(0);
}

int
main(void)
{
  int lowpipe[2];
  int highpipe[2];
  int readypipe[2];
  int lowpid, highpid;
  char signal;

  if (pipe(lowpipe) < 0 || pipe(highpipe) < 0 || pipe(readypipe) < 0) {
    printf("Pipe creation failed\n");
    exit(1);
  }

  // Parent remains above both children during preparation.
  if (setpriority(49) < 0)
    exit(1);

  lowpid = fork();

  if (lowpid < 0)
    exit(1);

  if (lowpid == 0) {
    close(lowpipe[1]);
    close(highpipe[0]);
    close(highpipe[1]);
    close(readypipe[0]);

    worker(5, lowpipe[0], readypipe[1]);
  }

  highpid = fork();

  if (highpid < 0)
    exit(1);

  if (highpid == 0) {
    close(highpipe[1]);
    close(lowpipe[0]);
    close(lowpipe[1]);
    close(readypipe[0]);

    worker(40, highpipe[0], readypipe[1]);
  }

  // Parent keeps only the descriptors it needs.
  close(lowpipe[0]);
  close(highpipe[0]);
  close(readypipe[1]);

  // Wait for BOTH children to finish initialization.
  if (read(readypipe[0], &signal, 1) != 1)
    exit(1);

  if (read(readypipe[0], &signal, 1) != 1)
    exit(1);

  close(readypipe[0]);

  printf("Both workers ready: priorities 5 and 40\n");

  // Release both while the parent has priority 49.
  signal = 'S';

  if (write(lowpipe[1], &signal, 1) != 1)
    exit(1);

  if (write(highpipe[1], &signal, 1) != 1)
    exit(1);

  close(lowpipe[1]);
  close(highpipe[1]);

  // The parent blocks, leaving both workers RUNNABLE.
  wait(0);
  wait(0);

  printf("Scheduling test completed\n");

  exit(0);
}
