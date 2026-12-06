# Operating Systems · Lab 18: Build a User-Level Thread Switch
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track B: Build your own small OS (xv6)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to implement cooperative user-level threading and context switching in xv6-riscv without modifying the kernel:
1. Defining `struct context` (callee-saved registers `ra`, `sp`, `s0`–`s11`), `thread_create()`, and `thread_schedule()` in `user/uthread.c`.
2. Implementing the RISC-V assembly context switch routine `thread_switch` in `user/uthread_switch.S`.
3. Building and running `uthread` in xv6 to verify round-robin cooperative scheduling across `thread_a`, `thread_b`, and `thread_c`.

---

## Part 1 & Part 2. User-Level Context Switch (`uthread`)

### Expected Output

```text
$ uthread
thread_a started
thread_b started
thread_c started
thread_c 0
thread_a 0
thread_b 0
thread_c 1
thread_a 1
thread_b 1
...
thread_c 99
thread_a 99
thread_b 99
thread_c: exit after 100
thread_a: exit after 100
thread_b: exit after 100
thread_schedule: no runnable threads
```
**Figure 18.1 – Cooperative round-robin execution of three user-level threads in xv6.**

### Observe Question & Answer

1. **What exactly does `thread_switch` save and load? Why is `ra` the register that makes execution continue in the other thread?**  
   `thread_switch` saves and loads the **14 RISC-V callee-saved registers**: `ra`, `sp`, and `s0`–`s11` (112 bytes total). Because `thread_switch` ends with `ret` (which jumps to the address stored in `ra`), loading `new->ra` transfers control directly to the target thread—either the entry point `func` set by `thread_create()` on the first switch, or the instruction immediately following `thread_switch()` in `thread_schedule()` when resuming a previously yielded thread on its own stack (`sp`).
