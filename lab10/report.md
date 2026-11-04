# Operating Systems · Lab 10: Add Your Own System Call: trace
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track B: Build your own small OS (xv6)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to implement a new system call, `trace(int mask)`, inside the **xv6-riscv** kernel and a corresponding user-space utility `user/trace.c`:
1. Assigning syscall number `23` (`SYS_trace`) in `kernel/syscall.h`, declaring `trace(int)` in `user/user.h`, and generating the `ecall` stub in `user/usys.pl`.
2. Adding `trace_mask` to `struct proc` (`kernel/proc.h`), implementing `sys_trace()` (`kernel/sysproc.c`), registering it and `syscallnames[]` in `kernel/syscall.c`, and propagating `trace_mask` across `fork()` in `kernel/proc.c`.
3. Verifying selective syscall tracing with bitmasks (`32`, `2147483647`, `2`, `65536`).

---

## Part 1 & Part 2. Implementing `SYS_trace` (23) and `user/trace.c`

### Expected Output (`trace 32 grep hello README`)

```text
$ trace 32 grep hello README
3: syscall read -> 1023
3: syscall read -> 965
3: syscall read -> 453
3: syscall read -> 0
```
**Figure 10.1 – Tracing `SYS_read` (mask 32) during `grep hello README` in xv6.**

---

## Part 3. Playing with the Bitmask

### Expected Outputs

```text
$ trace 2147483647 grep hello README
4: syscall trace -> 0
4: syscall exec -> 3
4: syscall open -> 3
4: syscall read -> 1023
4: syscall read -> 965
4: syscall read -> 453
4: syscall read -> 0
4: syscall close -> 0
```

```text
$ trace 65536 echo hi
hi69: syscall write -> 2
69: syscall write -> 1
```
**Figure 10.2 – Tracing all syscalls and tracing `SYS_write` (mask 65536) in xv6.**

### Observe Questions & Answers

1. **In `trace 32 grep hello README` why do you see only `read`, and not `open` or `close`?**  
   `32` equals `2^5`, so only bit `5` (`SYS_read`) is set in `trace_mask`. `SYS_open` (15) and `SYS_close` (21) have their bits cleared, so `(p->trace_mask >> num) & 1` evaluates to `0` for them.

2. **In `forkforkfork`, three different pids print lines. Which line of code from Part 2 makes that possible?**  
   `np->trace_mask = p->trace_mask;` in `fork()` (`kernel/proc.c`), which inherits the parent's `trace_mask` into each newly spawned child process.

3. **In `trace 65536 echo hi` the trace line is printed between `"hi"` and the new line. Why? (How many times does `echo` call `write`?)**  
   `echo` calls `write()` **twice**: first to output `"hi"` (2 bytes) and second to output `"\n"` (1 byte). Since `syscall()` calls `printk` right after `syscalls[num]()` returns, the trace line for the first `write` is printed immediately after `"hi"` and before the second `write` emits the newline.

4. **Which mask traces both `open` (15) and `close` (21), and nothing else?**  
   `(1 << 15) | (1 << 21) = 32768 + 2097152 = 2129920`.
