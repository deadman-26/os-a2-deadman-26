#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static struct pinfo info[NPROC];

int
main(void)
{
  int n, pid, before = -1, after = -1;
  int sched_before = -1, sched_after = -1;

  pid = getpid();
  n = getpinfo(info, NPROC);

  if (n <= 0) {
    printf("FAIL: getpinfo returned %d\n", n);
    exit(1);
  }

  printf("PID STATE LEVEL TICKS NSCHED CTIME NAME\n");

  for (int i = 0; i < n; i++) {
    printf("%d %d %d %d %d %d %s\n",
           info[i].pid,
           info[i].state,
           info[i].level,
           info[i].runticks,
           info[i].nsched,
           info[i].ctime,
           info[i].name);

    if (info[i].pid == pid) {
      before = info[i].runticks;
      sched_before = info[i].nsched;
    }
  }

  if (before < 0) {
    printf("FAIL: current process missing\n");
    exit(1);
  }

  if (getpinfo(info, -1) != -1) {
    printf("FAIL: negative max\n");
    exit(1);
  }

  if (getpinfo(info, 0) != 0) {
    printf("FAIL: zero max\n");
    exit(1);
  }

  if (getpinfo(info, 1) != 1) {
    printf("FAIL: maximum entry limit\n");
    exit(1);
  }

  int start = uptime();

  while (uptime() - start < 10) {
    for (volatile int i = 0; i < 10000; i++) {
    }
  }

  n = getpinfo(info, NPROC);

  for (int i = 0; i < n; i++) {
    if (info[i].pid == pid) {
      after = info[i].runticks;
      sched_after = info[i].nsched;
    }
  }

  printf("Runtime ticks before: %d\n", before);
  printf("Runtime ticks after: %d\n", after);
  printf("Scheduling count before: %d\n", sched_before);
  printf("Scheduling count after: %d\n", sched_after);

  if (after <= before || sched_after <= sched_before) {
    printf("FAIL: counters did not increase\n");
    exit(1);
  }

  printf("PASS: basic scheduling statistics tests\n");
  exit(0);
}
