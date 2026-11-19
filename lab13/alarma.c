/*
 * alarma.c - Catching a 1-second timer interrupt via SIGALRM.
 * Build: gcc -Wall -Wextra -o alarma alarma.c
 */
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t alarm_fired = 0;

static void handle_sigalrm(int signo) {
    (void)signo;
    alarm_fired = 1;
}

static void register_handler(int signo, void (*fn)(int)) {
    struct sigaction act = {0};
    act.sa_handler = fn;
    sigaction(signo, &act, NULL);
}

int main(void) {
    register_handler(SIGALRM, handle_sigalrm);

    printf("waiting for the timer...\n");
    alarm(1);
    pause();
    printf("interrupted! ticks = %d\n", alarm_fired);
    return 0;
}
