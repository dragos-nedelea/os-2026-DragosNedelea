/*
 * race.c - Unsynchronized concurrent increments demonstrating lost updates.
 * Build: gcc -Wall -pthread -o race race.c
 */
#include <pthread.h>
#include <stdio.h>

#define ITERATIONS 1000000

static long shared_counter = 0;

static void *increment_worker(void *arg) {
    (void)arg;
    for (int step = 0; step < ITERATIONS; step++)
        shared_counter++;
    return NULL;
}

int main(void) {
    pthread_t worker_a, worker_b;
    pthread_create(&worker_a, NULL, increment_worker, NULL);
    pthread_create(&worker_b, NULL, increment_worker, NULL);
    pthread_join(worker_a, NULL);
    pthread_join(worker_b, NULL);

    printf("counter = %ld (expected %d)\n", shared_counter, 2 * ITERATIONS);
    return 0;
}
