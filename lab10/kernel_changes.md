# Kernel & User-Space Edits for Lab 10 (trace syscall in xv6)

## 1. kernel/syscall.h
```c
#define SYS_sync   22
#define SYS_trace  23
```

## 2. user/user.h
```c
int sync(void);
int trace(int);
```

## 3. user/usys.pl
```perl
entry("sync");
entry("trace");
```

## 4. kernel/proc.h (inside struct proc)
```c
  char name[16];               // Process name (debugging)
  int trace_mask;              // System call trace bitmask
```

## 5. kernel/sysproc.c
```c
uint64
sys_trace(void)
{
  int mask;
  argint(0, &mask);
  myproc()->trace_mask = mask;
  return 0;
}
```

## 6. kernel/syscall.c
```c
extern uint64 sys_sync(void);
extern uint64 sys_trace(void);

// inside syscalls[] table:
[SYS_sync]    = sys_sync,
[SYS_trace]   = sys_trace,

// above syscall():
static char *syscallnames[] = {
  [SYS_fork]    "fork",
  [SYS_exit]    "exit",
  [SYS_wait]    "wait",
  [SYS_pipe]    "pipe",
  [SYS_read]    "read",
  [SYS_kill]    "kill",
  [SYS_exec]    "exec",
  [SYS_fstat]   "fstat",
  [SYS_chdir]   "chdir",
  [SYS_dup]     "dup",
  [SYS_getpid]  "getpid",
  [SYS_sbrk]    "sbrk",
  [SYS_pause]   "pause",
  [SYS_uptime]  "uptime",
  [SYS_open]    "open",
  [SYS_write]   "write",
  [SYS_mknod]   "mknod",
  [SYS_unlink]  "unlink",
  [SYS_link]    "link",
  [SYS_mkdir]   "mkdir",
  [SYS_close]   "close",
  [SYS_sync]    "sync",
  [SYS_trace]   "trace",
};

// inside syscall(), right after p->trapframe->a0 = syscalls[num]();
  if ((p->trace_mask >> num) & 1)
    printk("%d: syscall %s -> %ld\n",
           p->pid, syscallnames[num], p->trapframe->a0);
```

## 7. kernel/proc.c (inside fork())
```c
  safestrcpy(np->name, p->name, sizeof(p->name));
  np->trace_mask = p->trace_mask;
```
