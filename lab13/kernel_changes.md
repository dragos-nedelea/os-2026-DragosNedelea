# Kernel & User-Space Edits for Lab 13 (Semaphores in xv6)

## 1. kernel/syscall.h
```c
#define SYS_sync     22
#define SYS_sem_init 24
#define SYS_sem_down 25
#define SYS_sem_up   26
```

## 2. user/user.h
```c
int sync(void);
int sem_init(int, int);
int sem_down(int);
int sem_up(int);
```

## 3. user/usys.pl
```perl
entry("sync");
entry("sem_init");
entry("sem_down");
entry("sem_up");
```

## 4. kernel/syscall.c
```c
extern uint64 sys_sync(void);
extern uint64 sys_sem_init(void);
extern uint64 sys_sem_down(void);
extern uint64 sys_sem_up(void);

// inside syscalls[] table:
[SYS_sync]     = sys_sync,
[SYS_sem_init] = sys_sem_init,
[SYS_sem_down] = sys_sem_down,
[SYS_sem_up]   = sys_sem_up,
```
