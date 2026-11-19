// mix.c: Demonstrates console interleaving vs semaphore-protected critical sections.
#include "kernel/types.h"
#include "user/user.h"

static void
emit_lines(const char *line, int use_lock)
{
  for (int row = 0; row < 5; row++) {
    if (use_lock)
      sem_down(3);
    for (const char *ch = line; *ch; ch++)
      write(1, ch, 1);
    if (use_lock)
      sem_up(3);
  }
}

int
main(int argc, char *argv[])
{
  (void)argv;
  int use_lock = (argc > 1);
  sem_init(3, 1);
  if (fork() == 0) {
    emit_lines("bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb\n", use_lock);
    exit(0);
  }
  emit_lines("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n", use_lock);
  wait(0);
  exit(0);
}
