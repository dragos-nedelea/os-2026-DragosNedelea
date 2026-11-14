/*
 * readers.c - First-readers-writers synchronization with two semaphores.
 * Build: gcc -Wall -pthread -o readers readers.c
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define NUM_READERS 3
#define NUM_WRITERS 2

static int shared_val = 0;
static int active_readers = 0;
static sem_t count_sem;
static sem_t room_sem;

static void enter_read(void) {
    sem_wait(&count_sem);
    if (++active_readers == 1)
        sem_wait(&room_sem);
    sem_post(&count_sem);
}

static void leave_read(void) {
    sem_wait(&count_sem);
    if (--active_readers == 0)
        sem_post(&room_sem);
    sem_post(&count_sem);
}

static void *reader_worker(void *arg) {
    long id = (long)arg;
    enter_read();
    printf("reader %ld reads %d  (readers inside: %d)\n", id, shared_val, active_readers);
    usleep(200000);
    leave_read();
    return NULL;
}

static void *writer_worker(void *arg) {
    long id = (long)arg;
    sem_wait(&room_sem);
    shared_val += 10;
    printf("writer %ld writes %d (alone)\n", id, shared_val);
    usleep(200000);
    sem_post(&room_sem);
    return NULL;
}

int main(void) {
    sem_init(&count_sem, 0, 1);
    sem_init(&room_sem, 0, 1);

    pthread_t r_threads[NUM_READERS], w_threads[NUM_WRITERS];
    pthread_create(&w_threads[0], NULL, writer_worker, (void *)1L);
    for (long idx = 0; idx < NUM_READERS; idx++)
        pthread_create(&r_threads[idx], NULL, reader_worker, (void *)(idx + 1));
    pthread_create(&w_threads[1], NULL, writer_worker, (void *)2L);

    for (int idx = 0; idx < NUM_READERS; idx++)
        pthread_join(r_threads[idx], NULL);
    for (int idx = 0; idx < NUM_WRITERS; idx++)
        pthread_join(w_threads[idx], NULL);

    sem_destroy(&count_sem);
    sem_destroy(&room_sem);
    return 0;
}
