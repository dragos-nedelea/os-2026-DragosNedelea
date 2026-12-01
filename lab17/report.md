# Operating Systems · Lab 17: Threads Share Memory, and Race
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track A: The real OS, from the outside (Linux)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to demonstrate that POSIX threads within a single process share the same virtual address space, and to observe how concurrent unsynchronized writes to a shared variable scale as thread count increases:
1. Running `fire.c` with multiple threads incrementing a global `counter` without synchronization.
2. Scaling from 2 threads to 4 threads (`THREADS = 4`) and analyzing why the number of lost updates increases.

---

## Part 1 & Part 2. Shared Memory and Scaling the Race: `fire.c`

### Execution Output (4 Threads)

```text
$ gcc -Wall -Wextra -pthread -o fire fire.c
$ ./fire
thread 1 sees counter = 0
thread 2 sees counter = 0
thread 3 sees counter = 0
thread 4 sees counter = 0
expected: 4000000
counter:  2335894  (lost updates: the race)

$ ./fire
thread 1 sees counter = 0
thread 2 sees counter = 0
thread 3 sees counter = 0
thread 4 sees counter = 0
expected: 4000000
counter:  1199010  (lost updates: the race)
```
**Figure 17.1 – Four threads sharing `counter` in `fire.c` and losing updates due to unsynchronized `counter++`.**

### Observe Questions & Answers

1. **Thread 2 prints a non-zero counter at the start. What does that prove about the memory of the two threads?**  
   It proves that both threads **share the exact same global memory (address space)**: changes made by Thread 1 to `counter` are immediately visible to Thread 2 without any IPC or copying.

2. **Why is the final counter less than 2000000 (or 4000000 with 4 threads), and different each run? Explain with the three steps of `counter++`.**  
   `counter++` is not atomic; the CPU executes three separate steps: **(1) load** `counter` from memory into a register, **(2) add 1** in the register, and **(3) store** the result back to memory. When two or more threads interleave these steps, they read the same stale value, increment it independently, and overwrite each other's writes—losing updates. Because thread scheduling and CPU core timing vary on every run, the exact number of lost updates differs each time.

3. **In one sentence: what single idea would stop the lost updates?**  
   Protect the `counter++` critical section with **mutual exclusion** (e.g., a `pthread_mutex_t` lock) or use an **atomic hardware instruction** (`atomic_fetch_add`) so that the load-add-store sequence cannot be interleaved by another thread.
