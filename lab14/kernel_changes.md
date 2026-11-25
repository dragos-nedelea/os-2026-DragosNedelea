# Kernel & User-Space Edits for Lab 14 (Backtrace and Periodic Alarm in xv6)

## Part 1: Kernel Stack Backtrace

### 1.1 `kernel/riscv.h`
```c
static inline uint64
r_fp(void)
{
  uint64 x;
  asm volatile("mv %0, s0" : "=r" (x));
  return x;
}
```

### 1.2 `kernel/defs.h`
```c
void            backtrace(void);
```

### 1.3 `kernel/printf.c`
```c
void
backtrace(void)
{
  printf("backtrace:\n");
  uint64 fp = r_fp();
  uint64 top = PGROUNDUP(fp);
  while (fp < top) {
    printf("%p\n", *(uint64*)(fp - 8));
    fp = *(uint64*)(fp - 16);
  }
}
```

### 1.4 `kernel/sysproc.c` (inside `sys_sleep()`)
```c
  backtrace();
```

---

## Part 2: Periodic Alarm (`sigalarm` and `sigreturn`)

### 2.1 `kernel/syscall.h`, `user/user.h`, `user/usys.pl`, `kernel/syscall.c`
```c
// kernel/syscall.h
#define SYS_sigalarm  27
#define SYS_sigreturn 28

// user/user.h
int sigalarm(int ticks, void (*handler)());
int sigreturn(void);
```
```perl
# user/usys.pl
entry("sigalarm");
entry("sigreturn");
```
```c
// kernel/syscall.c
extern uint64 sys_sigalarm(void);
extern uint64 sys_sigreturn(void);

[SYS_sigalarm]  = sys_sigalarm,
[SYS_sigreturn] = sys_sigreturn,
```

### 2.2 `kernel/proc.h` (inside `struct proc`)
```c
  int alarm_interval;          // ticks between alarms (0 = disabled)
  void (*alarm_handler)();     // user-space alarm handler
  int alarm_ticks;             // ticks elapsed since last alarm
  int alarm_active;            // 1 while handler is running (no re-entry)
  struct trapframe *alarm_tf;  // saved trapframe during alarm handler
```

### 2.3 `kernel/proc.c` (`allocproc` and `freeproc`)
```c
// In allocproc():
  if ((p->alarm_tf = (struct trapframe *)kalloc()) == 0) {
    freeproc(p);
    release(&p->lock);
    return 0;
  }
  p->alarm_interval = 0;
  p->alarm_handler = 0;
  p->alarm_ticks = 0;
  p->alarm_active = 0;

// In freeproc():
  if (p->alarm_tf)
    kfree((void *)p->alarm_tf);
  p->alarm_tf = 0;
  p->alarm_interval = 0;
  p->alarm_handler = 0;
  p->alarm_ticks = 0;
  p->alarm_active = 0;
```

### 2.4 `kernel/sysproc.c`
```c
uint64
sys_sigalarm(void)
{
  int interval;
  uint64 handler;
  argint(0, &interval);
  argaddr(1, &handler);

  struct proc *p = myproc();
  p->alarm_interval = interval;
  p->alarm_handler = (void (*)())handler;
  p->alarm_ticks = 0;
  p->alarm_active = 0;
  return 0;
}

uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  *p->trapframe = *p->alarm_tf;
  p->alarm_active = 0;
  return p->trapframe->a0;
}
```

### 2.5 `kernel/trap.c` (inside `usertrap()`, when `which_dev == 2`)
```c
  if (which_dev == 2) {
    if (p->alarm_interval > 0 && !p->alarm_active) {
      p->alarm_ticks++;
      if (p->alarm_ticks >= p->alarm_interval) {
        p->alarm_ticks = 0;
        p->alarm_active = 1;
        *p->alarm_tf = *p->trapframe;
        p->trapframe->epc = (uint64)p->alarm_handler;
      }
    }
    yield();
  }
```
