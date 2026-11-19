/*
 * fault.c - Catching a null-pointer write exception via SIGSEGV.
 * Build: gcc -Wall -Wextra -o fault fault.c
 */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void handle_sigsegv(int signo) {
    (void)signo;
    static const char msg[] = "caught SIGSEGV: a trap from a bad memory access\n";
    write(STDERR_FILENO, msg, sizeof(msg) - 1);
    _exit(1);
}

int main(void) {
    struct sigaction act = {0};
    act.sa_handler = handle_sigsegv;
    sigaction(SIGSEGV, &act, NULL);

    printf("about to touch address 0...\n");
    fflush(stdout);
    int *bad_ptr = NULL;
    *bad_ptr = 42;
    printf("this line never runs\n");
    return 0;
}
