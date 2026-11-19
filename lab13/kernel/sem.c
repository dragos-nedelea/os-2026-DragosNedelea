// sem.c: Counting semaphores inside the xv6 kernel (Lab 13).
#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"
#include "proc.h"

#define NSEM 8

struct ksem {
  struct spinlock lock;
  int count;
};

static struct ksem sem_table[NSEM];

static struct ksem *
lookup_sem(int id)
{
  if (id < 0 || id >= NSEM)
    return 0;
  return &sem_table[id];
}

uint64
sys_sem_init(void)
{
  int id, initial;
  argint(0, &id);
  argint(1, &initial);
  struct ksem *sp = lookup_sem(id);
  if (sp == 0 || initial < 0)
    return -1;

  acquire(&sp->lock);
  sp->count = initial;
  release(&sp->lock);
  return 0;
}

uint64
sys_sem_down(void)
{
  int id;
  argint(0, &id);
  struct ksem *sp = lookup_sem(id);
  if (sp == 0)
    return -1;

  acquire(&sp->lock);
  while (sp->count == 0) {
    sleep_prepare(sp);
    release(&sp->lock);
    sleep();
    acquire(&sp->lock);
    if (killed(myproc())) {
      release(&sp->lock);
      return -1;
    }
  }
  sp->count--;
  release(&sp->lock);
  return 0;
}

uint64
sys_sem_up(void)
{
  int id;
  argint(0, &id);
  struct ksem *sp = lookup_sem(id);
  if (sp == 0)
    return -1;

  acquire(&sp->lock);
  sp->count++;
  wakeup(sp);
  release(&sp->lock);
  return 0;
}
