
#include "kernel/types.h"
#include "user/user.h"

#define HIGH_PRIORITY 40
#define LOW_PRIORITY  0
#define HIGH_DURATION 80

static void
worker(int priority, int startfd, int readyfd)
{
  char signal = 'R';
  volatile unsigned long result = 0;

  // Assign the worker's base priority.
  if (setpriority(priority) < 0) {
    printf("setpriority failed\n");
    exit(1);
  }

  // Inform the parent that this worker is ready.
  if (write(readyfd, &signal, 1) != 1) {
    printf("ready signal failed\n");
    exit(1);
  }

  close(readyfd);

  // Block until the parent releases this worker.
  if (read(startfd, &signal, 1) != 1) {
    printf("start signal failed\n");
    exit(1);
  }

  close(startfd);

  uint start = uptime();

  printf("START priority %d at tick %d\n", priority, start);

  if (priority == HIGH_PRIORITY) {

    // Keep the high-priority worker CPU-bound for 80 ticks.
    while (uptime() - start < HIGH_DURATION) {
      result++;
    }

  } else {

    // Short workload for the low-priority worker.
    for (unsigned long i = 0; i < 100000UL; i++) {
      result += i % 7;
    }
  }
  if (result == 0) {
    printf("Unexpected calculation result\n");
    exit(1);
  }
  printf("END priority %d at tick %d\n", priority, uptime());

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
    printf("pipe creation failed\n");
    exit(1);
  }

  // Parent has the highest base priority during setup.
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

    worker(LOW_PRIORITY, lowpipe[0], readypipe[1]);
  }

  highpid = fork();

  if (highpid < 0)
    exit(1);

  if (highpid == 0) {
    close(highpipe[1]);
    close(lowpipe[0]);
    close(lowpipe[1]);
    close(readypipe[0]);

    worker(HIGH_PRIORITY, highpipe[0], readypipe[1]);
  }

  close(lowpipe[0]);
  close(highpipe[0]);
  close(readypipe[1]);

  // Wait until BOTH workers are initialized.
  if (read(readypipe[0], &signal, 1) != 1)
    exit(1);

  if (read(readypipe[0], &signal, 1) != 1)
    exit(1);

  close(readypipe[0]);

  printf("Both workers ready: LOW=0, HIGH=40\n");

  signal = 'S';

  // Release both workers.
  if (write(lowpipe[1], &signal, 1) != 1)
    exit(1);

  if (write(highpipe[1], &signal, 1) != 1)
    exit(1);

  close(lowpipe[1]);
  close(highpipe[1]);

  // The parent blocks while the workers compete.
  wait(0);
  wait(0);

  printf("Aging test completed\n");

  exit(0);
}
