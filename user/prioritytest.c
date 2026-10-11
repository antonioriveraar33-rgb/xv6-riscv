#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int pid;

  // Test 1: Check initial priority.
  printf("Initial priority: %d\n", getpriority());

  // Test 2: Set priority to 10.
  if (setpriority(10) < 0) {
    printf("ERROR: setpriority(10) failed\n");
    exit(1);
  }

  printf("Updated priority: %d\n", getpriority());

  // Test 3: Check priority inheritance.
  pid = fork();

  if (pid < 0) {
    printf("ERROR: fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    printf("Child inherited priority: %d\n", getpriority());
    exit(0);
  }

  wait(0);

  // Test 4: Reject an invalid priority.
  if (setpriority(50) == -1) {
    printf("Invalid priority 50 correctly rejected\n");
  } else {
    printf("ERROR: priority 50 was accepted\n");
    exit(1);
  }

  // Test 5: Confirm that the priority was not changed.
  printf("Final priority: %d\n", getpriority());

  // Test 6: Run ps as a child to show priority inheritance.
  pid = fork();

  if (pid < 0) {
    printf("ERROR: second fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    printf("Running ps from priority 10 process:\n");

    char *args[] = {"ps", 0};
    exec("ps", args);

    printf("ERROR: exec ps failed\n");
    exit(1);
  }

  wait(0);

  exit(0);
}
