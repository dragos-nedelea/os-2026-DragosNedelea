/*
 * mutex.c - Concurrent counter protected by a POSIX mutex.
 * Build: gcc -Wall -pthread -o mutex mutex.c
 */
#include <pthread.h>
#include <stdio.h>

#define ITERATIONS 1000000

static long shared_counter = 0;
static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *safe_increment(void *arg) {
    (void)arg;
    for (int step = 0; step < ITERATIONS; step++) {
        pthread_mutex_lock(&counter_mutex);
        shared_counter++;
        pthread_mutex_unlock(&counter_mutex);
    }
    return NULL;
}

int main(void) {
    pthread_t worker_a, worker_b;
    pthread_create(&worker_a, NULL, safe_increment, NULL);
    pthread_create(&worker_b, NULL, safe_increment, NULL);
    pthread_join(worker_a, NULL);
    pthread_join(worker_b, NULL);

    printf("counter = %ld (expected %d)\n", shared_counter, 2 * ITERATIONS);
    return 0;
}
