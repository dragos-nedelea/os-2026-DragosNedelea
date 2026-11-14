/*
 * deadlock.c - Deadlock prevention via strict global lock ordering (mtx_first -> mtx_second).
 * Build: gcc -Wall -pthread -o deadlock deadlock.c
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

static pthread_mutex_t mtx_first = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t mtx_second = PTHREAD_MUTEX_INITIALIZER;

static void acquire_both_ordered(const char *who, const char *msg) {
    pthread_mutex_lock(&mtx_first);
    printf("%s: %s\n", who, msg);
    sleep(1);
    pthread_mutex_lock(&mtx_second);
    printf("%s: I have both\n", who);
    pthread_mutex_unlock(&mtx_second);
    pthread_mutex_unlock(&mtx_first);
}

static void *task_one(void *arg) {
    (void)arg;
    acquire_both_ordered("one", "I have A, I want B");
    return NULL;
}

static void *task_two(void *arg) {
    (void)arg;
    acquire_both_ordered("two", "I have B, I want A");
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, task_one, NULL);
    pthread_create(&t2, NULL, task_two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("done\n");
    return 0;
}
