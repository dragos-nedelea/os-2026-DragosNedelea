/*
 * order.c - Enforcing execution order between two threads using a zero-initialized semaphore.
 * Build: gcc -Wall -pthread -o order order.c
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static char shared_msg[32];
static sem_t data_ready;

static void *producer_thread(void *arg) {
    (void)arg;
    sleep(1);
    strcpy(shared_msg, "hello");
    printf("A: message written\n");
    sem_post(&data_ready);
    return NULL;
}

static void *consumer_thread(void *arg) {
    (void)arg;
    printf("B: waiting for the message...\n");
    sem_wait(&data_ready);
    printf("B: I read \"%s\"\n", shared_msg);
    return NULL;
}

int main(void) {
    sem_init(&data_ready, 0, 0);

    pthread_t t_writer, t_reader;
    pthread_create(&t_reader, NULL, consumer_thread, NULL);
    pthread_create(&t_writer, NULL, producer_thread, NULL);
    pthread_join(t_writer, NULL);
    pthread_join(t_reader, NULL);

    sem_destroy(&data_ready);
    return 0;
}
