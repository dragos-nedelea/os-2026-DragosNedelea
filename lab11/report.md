# Operating Systems · Lab 11: The Race and the Semaphore
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track A: The real OS, from the outside (Linux)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to observe data races on shared memory between POSIX threads and to eliminate them using mutexes and semaphores in three distinct roles:
1. Demonstrating lost updates in an unprotected shared counter (`race.c`).
2. Enforcing mutual exclusion with `pthread_mutex_t` (`mutex.c`) and a binary semaphore (`sem.c`).
3. Using a semaphore initialized to `0` as a one-way event signal (`order.c`).
4. Using a semaphore initialized to `N` as a resource counter (`parking.c`).

---

## Part 1. Seeing the Data Race: `race.c`

### Execution Output

```text
$ ./race
counter = 1009761 (expected 2000000)
$ ./race
counter = 1071575 (expected 2000000)
$ ./race
counter = 1292179 (expected 2000000)
```
**Figure 11.1 – Unprotected concurrent increments in `race.c` losing updates.**

### Observe Questions & Answers

1. **`counter++` looks like one step. Write the three steps the CPU really does.**  
   1. **Load (read):** Read `counter` from memory into a CPU register.  
   2. **Add:** Increment the value in the register by `1`.  
   3. **Store (write):** Write the register value back to `counter` in memory.

2. **Describe, with those steps, how two threads can lose one addition.**  
   Suppose `counter = 10`. Thread A loads `10` into its register, and before it stores `11`, Thread B also loads `10` into its own register. Thread A adds `1` and stores `11`. Thread B adds `1` to its stale `10` and also stores `11`. Two increments executed, but `counter` only increased by `1` — one addition was lost.

3. **Why is the result different at every run?**  
   Because thread scheduling and CPU core interleaving are non-deterministic: timer interrupts, cache coherence delays, and OS scheduler decisions vary on every execution, changing how often the two threads overlap in their load-add-store sequences.

---

## Part 2. Fixing the Race: `mutex.c` and `sem.c`

### Execution Output

```text
$ ./mutex
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
counter = 2000000 (expected 2000000)
```
**Figure 11.2 – Mutex-protected counter consistently reaching 2,000,000.**

### Observe Questions & Answers

1. **Run `mutex` and `sem` three times each. Is the answer always 2,000,000?**  
   **Yes.** Both `mutex.c` (with `pthread_mutex_lock`/`unlock`) and `sem.c` (with `sem_init(&s, 0, 1)`) guarantee that only one thread executes `counter++` at a time, so the final value is always `2000000`.

2. **What would happen in `sem.c` with `sem_init(&s, 0, 2)`? Try it and explain.**  
   With an initial value of `2`, **both threads can enter the critical section simultaneously** (`2 -> 1 -> 0` before any thread blocks). Mutual exclusion is broken, so `counter++` races again and the final count drops below `2000000`.

3. **Why is the locked version slower?**  
   Acquiring and releasing a lock on every iteration adds atomic read-modify-write instructions, memory barriers, and kernel futex/wait overhead when threads contend for the lock, whereas `race.c` executes unsynchronized memory accesses.

---

## Part 3. A Semaphore as a Signal: `order.c`

### Expected Output

```text
$ ./order
B: waiting for the message...
A: message written
B: I read "hello"
```
**Figure 11.3 – Ordering thread execution with a semaphore initialized to 0.**

### Observe Questions & Answers

1. **Change the start value to `1` (`sem_init(&ready, 0, 1)`), compile, run. What does B read now, and why?**  
   B does **not** wait for A: `sem_wait(&ready)` decrements `1` to `0` immediately and proceeds before A's `sleep(1)` finishes, so B reads an **empty string `""`** (uninitialized/zeroed global `message` buffer).

2. **Put it back to `0`. In one sentence: what does a semaphore that starts at `0` mean?**  
   A semaphore initialized to `0` represents a **signal / closed gate**: no event has occurred yet, so any thread calling `sem_wait()` blocks until another thread signals completion with `sem_post()`.

---

## Part 4. A Semaphore as a Counter: `parking.c`

### Expected Output

```text
car 1 enters (inside: 1)
car 2 enters (inside: 2)
car 3 enters (inside: 3)
car 1 leaves (inside: 2)
car 4 enters (inside: 3)
...
car 6 leaves (inside: 0)
```
**Figure 11.4 – Bounding concurrent access to 3 slots using a counting semaphore.**

### Observe Questions & Answers

1. **What is the largest value of `inside` you see? Which line of code guarantees it?**  
   The largest value of `inside` is **`3`**. It is guaranteed by **`sem_wait(&places);`** combined with **`sem_init(&places, 0, PLACES);`** (where `PLACES` is `3`), which blocks a 4th car until one of the 3 parked cars calls `sem_post(&places)`.

2. **Set `PLACES` to `1`. What does the semaphore become?**  
   It becomes a **binary semaphore (mutex)** allowing at most one car inside the parking lot at a time.
