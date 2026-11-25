# Operating Systems · Lab 14: Backtrace and a Periodic Alarm
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track B: Build your own small OS (xv6)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to extend the xv6-riscv trap and stack machinery in two ways:
1. Implementing `backtrace()` in `kernel/printf.c` by walking the RISC-V frame pointer (`s0`) chain within the current kernel stack page.
2. Implementing a periodic user-space timer alarm via `sigalarm(n, fn)` and `sigreturn()` (`kernel/sysproc.c`, `kernel/trap.c`, `kernel/proc.c`, `kernel/proc.h`), saving and restoring the full `trapframe` and preventing handler re-entrancy.

---

## Part 1. Kernel Stack Backtrace (`backtrace`)

### Expected Output (`bttest`)

```text
$ bttest
backtrace:
0x0000000080002cda
0x0000000080002bb6
0x0000000080002898
```
**Figure 14.1 – Kernel stack frame pointer traversal in `backtrace()` called from `sys_sleep()`.**

### Observe Question & Answer

1. **How many addresses does `backtrace` print? What does each one point to?**  
   `backtrace()` prints **3 addresses**. Each address is a saved return address (`*(uint64*)(fp - 8)`) pointing to the instruction right after the function call in each active kernel stack frame (`sys_sleep()`'s caller `syscall()`, then `usertrap()`, down to the base of the kernel stack page).

---

## Part 2. Periodic Alarm (`sigalarm` and `sigreturn`)

### Expected Output (`alarmtest`)

```text
$ alarmtest
alarmtest starting
test0 start
..........alarm!
test0 passed
test1 start
..alarm!
..alarm!
test1 passed
test2 start
................alarm!
test2 passed
```
**Figure 14.2 – `alarmtest` passing `test0`, `test1` (register save/restore), and `test2` (no re-entrancy).**

### Observe Question & Answer

1. **Why must `sigreturn` restore the saved registers? What would break without it?**  
   Executing the user-space alarm handler overwrites `epc` and caller-saved registers (`a0`–`a7`, `t0`–`t6`, `ra`). Without restoring the saved `trapframe` in `sys_sigreturn()` (and returning `p->trapframe->a0` so `a0` is preserved), the interrupted user program would resume with corrupted registers and fail `test1`/`test2` or crash.
