# Operating Systems · Lab 13: Signals (Linux) & Kernel Semaphores (xv6)
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Tracks:** Track A (Linux) & Track B (xv6)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

This laboratory covers both user-space trap delivery via POSIX signals on Linux and kernel-space semaphore implementation in xv6-riscv:
1. Catching a timer interrupt as `SIGALRM` (`alarma.c`) and a page-fault exception as `SIGSEGV` (`fault.c`) on Linux.
2. Implementing counting semaphores (`SYS_sem_init = 24`, `SYS_sem_down = 25`, `SYS_sem_up = 26`) inside the xv6 kernel (`kernel/sem.c`) and testing them with `user/semtest.c` and `user/mix.c`.

---

## Track A (Linux): Catching Traps as Signals

### Part 1 & Part 2 Execution Output

```text
$ ./alarma
waiting for the timer...
interrupted! ticks = 1

$ ./fault; echo "exit=$?"
about to touch address 0...
caught SIGSEGV: a trap from a bad memory access
exit=1
```
**Figure 13.1 – Handling `SIGALRM` (timer interrupt) and `SIGSEGV` (memory fault exception) in Linux.**

### Observe Questions & Answers (Track A)

1. **(`alarma.c`) Which trap cause delivered this signal: a system call, an interrupt, or an exception?**  
   An **interrupt** (specifically, a hardware timer interrupt after 1 second, which the kernel converts into `SIGALRM` for the process).

2. **(`fault.c`) The line after `*p = 42` never runs. Why not? What would happen without the handler?**  
   Writing to address `0` (`NULL`) triggers a hardware page-fault exception; the CPU traps into the kernel, which delivers `SIGSEGV` to the process. Our `on_segv` handler terminates the process immediately via `_exit(1)` without returning to `main()`. Without the handler, the kernel's default action for `SIGSEGV` would kill the process immediately (and optionally dump core).

3. **(Compare) In one sentence each: how is the `SIGALRM` trap different from the `SIGSEGV` trap?**  
   - `SIGALRM` is triggered by an **asynchronous external hardware timer interrupt** that the program requested via `alarm(1)`.  
   - `SIGSEGV` is triggered by a **synchronous CPU exception** caused directly by an invalid instruction/memory access executed by the program itself.

---

## Track B (xv6): Semaphores in Your Own Kernel

### Expected Output (`semtest` and `mix`)

```text
$ semtest
parent: done, I let the child go
child: I ran after the parent
ping 1
 pong 1
ping 2
 pong 2
ping 3
 pong 3
semtest: OK
```

```text
$ mix lock
AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb
bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb
bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb
bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb
bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb
```
**Figure 13.2 – Kernel semaphore synchronization (`semtest`) and mutual exclusion (`mix lock`) in xv6.**

### Observe Questions & Answers (Track B)

1. **Without the lock, why do the letters mix? (How many system calls does one line cost?)**  
   Each 31-character line costs **31 separate `write(1, p, 1)` system calls**. Because xv6 runs across multiple CPUs in QEMU and schedules both processes concurrently, their single-character writes interleave on the console.

2. **With the lock every line is whole. Which two lines of `mix.c` make one line a critical section?**  
   `sem_down(3);` before the inner `for` loop and `sem_up(3);` after the inner `for` loop in `lines()`.

3. **In `sem_down` the test is `while (s->value == 0)`, not `if`. Why can a process wake up and still find `0`?**  
   `wakeup(s)` wakes **all** processes sleeping on `s`. If another woken process acquires `s->lock` first and decrements `s->value` back to `0`, the remaining woken process must re-check `s->value == 0` in a `while` loop and sleep again.

4. **`sem_down` calls `release(&s->lock)` BEFORE `sleep()`. What would go wrong if it slept holding the spinlock?**  
   **Deadlock:** `sem_up()` needs `acquire(&s->lock)` to increment `s->value` and call `wakeup(s)`. If the sleeping process kept `s->lock` held, `sem_up()` would spin forever waiting for the lock and could never wake the sleeper.
