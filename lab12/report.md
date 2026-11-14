# Operating Systems · Lab 12: Producer, Consumer and the Other Tools
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track A: The real OS, from the outside (Linux)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to combine mutexes, semaphores, and condition variables to solve classic concurrency synchronization problems and prevent deadlocks:
1. Implementing the bounded-buffer Producer–Consumer problem (`prodcons.c`) with two counting semaphores (`empty`, `full`) and a mutex.
2. Implementing thread signaling with a condition variable and mutex (`condvar.c`).
3. Implementing the Readers–Writers problem (`readers.c`) allowing concurrent readers while keeping writers exclusive.
4. Constructing a two-mutex deadlock and eliminating it through consistent lock ordering (`deadlock.c`).

---

## Part 1. Producer and Consumer: `prodcons.c`

### Expected Output

```text
put 1    (in buffer: 1)
put 2    (in buffer: 2)
put 3    (in buffer: 3)
put 4    (in buffer: 4)
   take 1 (in buffer: 3)
put 5    (in buffer: 4)
...
   take 8 (in buffer: 0)
```
**Figure 12.1 – Bounded-buffer synchronization with `empty`, `full`, and `lock`.**

### Observe Questions & Answers

1. **The producer is fast, yet `"in buffer"` never goes above 4. Which call stops it?**  
   **`sem_wait(&empty);`** stops the producer once 4 items are in the buffer (`empty` reaches `0`), blocking it until the consumer calls `sem_post(&empty)`.

2. **Who waits at the start: the consumer or the producer? Which call makes it wait?**  
   The **consumer** waits at the start because `full` is initialized to `0`. The call **`sem_wait(&full);`** blocks the consumer until the producer inserts an item and calls `sem_post(&full)`.

3. **In `producer()`, swap the first two lines: lock the mutex BEFORE `sem_wait(&empty)`. Run it. What happens when the buffer is full, and why?**  
   The program **deadlocks** once the buffer becomes full! The producer holds `lock` while blocked in `sem_wait(&empty)`, and the consumer needs `lock` in order to remove an item and call `sem_post(&empty)`. Neither thread can proceed.

---

## Part 2. The Condition Variable: `condvar.c`

### Execution Output

```text
$ ./condvar
B: not ready, I sleep
A: message written
B: I read "hello"
```
**Figure 12.2 – Condition variable signaling between writer A and reader B.**

### Observe Questions & Answers

1. **In `order.c` (Lab 11) the semaphore itself remembered that the message was ready. Here, which variable remembers it?**  
   The shared integer variable **`ready`** (protected by `lock`) remembers whether the message has been written.

2. **Replace `while (!ready)` with `if (!ready)`, compile, run. Does it still work here?**  
   With only two threads and no spurious wakeups, it usually still appears to work in simple runs.

3. **Then why do we write `while`? Give one reason why a thread can wake up and still find `ready == 0`.**  
   1) **Spurious wakeups:** `pthread_cond_wait()` is allowed by POSIX to return even without a signal.  
   2) **Stolen wakeup (multiple consumers):** Another consumer thread can acquire the mutex first and reset `ready` to `0` before the woken thread re-acquires `lock`.

---

## Part 3. Readers and Writers: `readers.c`

### Expected Output

```text
writer 1 writes 10 (alone)
reader 1 reads 10  (readers inside: 1)
reader 2 reads 10  (readers inside: 2)
reader 3 reads 10  (readers inside: 3)
writer 2 writes 20 (alone)
```
**Figure 12.3 – Concurrent readers sharing `room` while writers acquire exclusive access.**

### Observe Questions & Answers

1. **Three readers are inside at the same time, but a writer is always alone. Which two lines of `reader()` make that possible?**  
   **`if (++readers == 1) sem_wait(&room);`** (only the first reader locks out writers; subsequent readers enter without waiting on `room`) and **`if (--readers == 0) sem_post(&room);`** (only the last reader unlocks `room` for writers).

2. **Why does the counter `readers` need its own lock (`rlock`)? What could go wrong without it?**  
   Without `rlock`, two readers executing `++readers` or `--readers` concurrently would race: two readers could both see `readers == 1` and both block on `room`, or a lost decrement could leave `readers > 0` forever, permanently starving writers.

3. **Imagine readers that keep arriving without a pause. What happens to writer 2? (This problem has a name: starvation.)**  
   Because `readers` never drops to `0`, `sem_post(&room)` is never called, so **writer 2 starves** and waits indefinitely.

---

## Part 4. Deadlock and Consistent Lock Ordering: `deadlock.c`

### Execution Output (Fixed Version)

```text
$ ./deadlock; echo "exit code: $?"
one: I have A, I want B
one: I have both
two: I have B, I want A
two: I have both
done
exit code: 0
```
**Figure 12.4 – Deadlock eliminated by acquiring mutex `A` before `B` in both threads.**

### Observe Questions & Answers

1. **In the stuck run, which thread holds which mutex, and which one is each thread waiting for? Draw the circle.**  
   Thread `one` holds **A** and waits for **B**; Thread `two` holds **B** and waits for **A**.  
   Cycle: `one --(holds A, wants B)--> two --(holds B, wants A)--> one`.

2. **Remove both `sleep(1)` lines from the ORIGINAL version and run it ten times. Does it still always hang? Why is that worse, not better?**  
   Without `sleep(1)`, it **only hangs occasionally** (when both threads interleave between locking their first and second mutex). That is **worse** because the bug becomes an intermittent, timing-dependent Heisenbug that can pass testing and fail unpredictably in production.

3. **In one sentence: why can taking the locks in the same order never deadlock?**  
   Acquiring locks in a strict global order (`A` then `B`) makes a circular wait impossible, because any thread waiting for `B` cannot be holding `B` while waiting for `A`.
