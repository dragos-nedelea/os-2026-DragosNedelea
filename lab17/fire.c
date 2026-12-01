/*
 * fire.c - Four threads sharing one global counter without synchronization.
 * Build: gcc -Wall -Wextra -pthread -o fire fire.c
 */
#include <pthread.h>
#include <stdio.h>

#define INCREMENTS 1000000
#define WORKER_COUNT 4

static long shared_total = 0;

static void *worker_loop(void *arg) {
    long tid = (long)arg;
    printf("thread %ld sees counter = %ld\n", tid, shared_total);
    for (int step = 0; step < INCREMENTS; step++)
        shared_total++;
    return NULL;
}

int main(void) {
    pthread_t workers[WORKER_COUNT];
    for (long idx = 0; idx < WORKER_COUNT; idx++)
        pthread_create(&workers[idx], NULL, worker_loop, (void *)(idx + 1));
    for (int idx = 0; idx < WORKER_COUNT; idx++)
        pthread_join(workers[idx], NULL);

    printf("expected: %d\n", WORKER_COUNT * INCREMENTS);
    printf("counter:  %ld  (lost updates: the race)\n", shared_total);
    return 0;
}
