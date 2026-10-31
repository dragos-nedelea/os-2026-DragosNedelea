# Operating Systems · Lab 9: Watching System Calls with strace
**Course:** Operating Systems (OS 2026-2027)  
**Institution:** FCIM / FAF · Technical University of Moldova (UTM)  
**Student:** Dragos Nedelea (st. gr. FAF-241)  
**Checked by:** Patricia Reițman  
**Track:** Track A: The real OS, from the outside (Linux)  
**Chișinău 2026**

---

## Purpose of the Work (Scopul lucrării)

The objective of this laboratory is to observe the user-kernel boundary from outside a running process using `strace` on Linux, and to write a C program that invokes low-level file I/O system calls directly:
1. Inspecting the `openat`, `read`, `write`, and `close` system calls issued by a standard utility (`ls -l`).
2. Writing, compiling, and tracing `syscalls.c` using `open()`, `write()`, `read()`, and `close()` directly.
3. Summarizing and counting system call invocations with `strace -c`.

---

## Part 1. Watching a Real Command with `strace`

### Command & Sample Output

```bash
$ strace -f -e trace=openat,read,write,close ls -l
```

During execution, `ls -l` performs a sequence of `openat`, `read`, and `close` calls to load shared libraries, locale data, and directory entries, followed by `write(1, ...)` calls to print the formatted directory listing to the terminal.

**Figure 9.1 – Tracing file and I/O system calls of `ls -l` with `strace`.**

### Observe Question & Answer

1. **Which system call does `ls` use to print to the screen? To which descriptor does it write?**  
   `ls` uses the **`write()`** system call, writing to file descriptor **`1`** (standard output / `stdout`).

---

## Part 2. Direct System Calls in C: `syscalls.c`

### Execution Output

```text
$ gcc -Wall -Wextra -o syscalls syscalls.c
$ ./syscalls
open returned descriptor 3
write sent 14 bytes
read got 14 bytes: hello, kernel
```

### Expected `strace` Trace Output

```text
$ strace -e trace=openat,write,read,close ./syscalls
openat(AT_FDCWD, "note.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644) = 3
write(3, "hello, kernel\n", 14)         = 14
close(3)                                = 0
openat(AT_FDCWD, "note.txt", O_RDONLY)  = 3
read(3, "hello, kernel\n", 63)          = 14
close(3)                                = 0
```
**Figure 9.2 – Direct `open`, `write`, `read`, and `close` system calls in `syscalls.c`.**

### Observe Question & Answer

1. **The descriptor returned by the first `openat` is 3, not 0, 1 or 2. Why are those three already taken?**  
   Every UNIX/Linux process starts with three standard file descriptors already open: **`0`** (`stdin`, standard input), **`1`** (`stdout`, standard output), and **`2`** (`stderr`, standard error). Because the kernel always assigns the lowest available file descriptor number, the first newly opened file receives **`3`**.

---

## Part 3. Counting System Calls with `strace -c`

### Command

```bash
$ strace -c cat syscalls.c > /dev/null
```

### Observe Question & Answer

1. **From the summary, how many `read` calls did `cat` make? Explain in one sentence why reading a file needs more than one `read`.**  
   `cat` makes **2 `read` calls** on `syscalls.c` itself (plus several startup `read` calls by the dynamic linker when loading `libc` and shared libraries, typically around 4–6 total in the `strace -c` summary). Reading a file needs more than one `read` because the program reads in buffer-sized chunks until a subsequent `read()` call returns **`0`** to signal end-of-file (EOF).
