/*
 * prodcons.c - Bounded ring-buffer producer/consumer synchronized with semaphores and a mutex.
 * Build: gcc -Wall -pthread -o prodcons prodcons.c
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define BUF_CAP 4
#define TOTAL_ITEMS 8

static int ring[BUF_CAP];
static int write_pos = 0, read_pos = 0, item_count = 0;
static sem_t slots_free, slots_used;
static pthread_mutex_t ring_lock = PTHREAD_MUTEX_INITIALIZER;

static void enqueue_item(int item) {
    pthread_mutex_lock(&ring_lock);
    ring[write_pos] = item;
    write_pos = (write_pos + 1) % BUF_CAP;
    item_count++;
    printf("put %d    (in buffer: %d)\n", item, item_count);
    pthread_mutex_unlock(&ring_lock);
}

static int dequeue_item(void) {
    pthread_mutex_lock(&ring_lock);
    int item = ring[read_pos];
    read_pos = (read_pos + 1) % BUF_CAP;
    item_count--;
    printf("   take %d (in buffer: %d)\n", item, item_count);
    pthread_mutex_unlock(&ring_lock);
    return item;
}

static void *producer_task(void *arg) {
    (void)arg;
    for (int val = 1; val <= TOTAL_ITEMS; val++) {
        sem_wait(&slots_free);
        enqueue_item(val);
        sem_post(&slots_used);
    }
    return NULL;
}

static void *consumer_task(void *arg) {
    (void)arg;
    for (int step = 0; step < TOTAL_ITEMS; step++) {
        sem_wait(&slots_used);
        (void)dequeue_item();
        sem_post(&slots_free);
        usleep(300000);
    }
    return NULL;
}

int main(void) {
    sem_init(&slots_free, 0, BUF_CAP);
    sem_init(&slots_used, 0, 0);

    pthread_t prod, cons;
    pthread_create(&cons, NULL, consumer_task, NULL);
    pthread_create(&prod, NULL, producer_task, NULL);
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    sem_destroy(&slots_free);
    sem_destroy(&slots_used);
    return 0;
}
