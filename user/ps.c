#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pstat.h"
#include "user/user.h"

static struct pstat processes[NPROC];

static char *
state_name(enum procstate state)
{
  switch (state) {
  case UNUSED:
    return "unused";
  case USED:
    return "used";
  case SLEEPING:
    return "sleeping";
  case RUNNABLE:
    return "runnable";
  case RUNNING:
    return "running";
  case ZOMBIE:
    return "zombie";
  default:
    return "unknown";
  }
}

int
main(void)
{
  int count = getprocs(processes);

  if (count < 0) {
    fprintf(2, "ps: getprocs failed\n");
    exit(1);
  }

uint now = uptime();

  printf("pid state size age priority ppid name\n");

  for (int i = 0; i < count; i++) {
    struct pstat *p = &processes[i];
uint age = 0;

if (p->state == RUNNABLE)
  age = now - p->readytime;

    printf("%d %s %ld %d %d %d %s\n",
       p->pid,
       state_name(p->state),
       p->size,
       age,
       p->priority,
       p->ppid,
       p->name);
  }

  exit(0);
}
