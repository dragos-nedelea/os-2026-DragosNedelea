/*
 * sem.c - Concurrent counter guarded by a binary semaphore (initial value 1).
 * Build: gcc -Wall -pthread -o sem sem.c
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define ITERATIONS 1000000

static long shared_counter = 0;
static sem_t bin_sem;

static void *sem_increment(void *arg) {
    (void)arg;
    for (int step = 0; step < ITERATIONS; step++) {
        sem_wait(&bin_sem);
        shared_counter++;
        sem_post(&bin_sem);
    }
    return NULL;
}

int main(void) {
    sem_init(&bin_sem, 0, 1);

    pthread_t worker_a, worker_b;
    pthread_create(&worker_a, NULL, sem_increment, NULL);
    pthread_create(&worker_b, NULL, sem_increment, NULL);
    pthread_join(worker_a, NULL);
    pthread_join(worker_b, NULL);

    printf("counter = %ld (expected %d)\n", shared_counter, 2 * ITERATIONS);
    sem_destroy(&bin_sem);
    return 0;
}
