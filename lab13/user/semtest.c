// semtest.c: Verification tests for xv6 kernel semaphores (Lab 13).
#include "kernel/types.h"
#include "user/user.h"

static void
run_order_test(void)
{
  sem_init(0, 0);
  if (fork() == 0) {
    sem_down(0);
    printf("child: I ran after the parent\n");
    exit(0);
  }
  pause(10);
  printf("parent: done, I let the child go\n");
  sem_up(0);
  wait(0);
}

static void
run_pingpong_test(void)
{
  sem_init(1, 1);
  sem_init(2, 0);
  if (fork() == 0) {
    for (int round = 1; round <= 3; round++) {
      sem_down(2);
      printf(" pong %d\n", round);
      sem_up(1);
    }
    exit(0);
  }
  for (int round = 1; round <= 3; round++) {
    sem_down(1);
    printf("ping %d\n", round);
    sem_up(2);
  }
  wait(0);
}

int
main(void)
{
  run_order_test();
  run_pingpong_test();
  printf("semtest: OK\n");
  exit(0);
}
