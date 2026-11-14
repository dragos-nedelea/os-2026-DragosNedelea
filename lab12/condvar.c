/*
 * condvar.c - Thread signaling using a mutex and POSIX condition variable.
 * Build: gcc -Wall -pthread -o condvar condvar.c
 */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static char payload[32];
static int is_ready = 0;
static pthread_mutex_t state_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t state_changed = PTHREAD_COND_INITIALIZER;

static void *sender_fn(void *arg) {
    (void)arg;
    sleep(1);
    pthread_mutex_lock(&state_lock);
    strcpy(payload, "hello");
    is_ready = 1;
    printf("A: message written\n");
    pthread_cond_signal(&state_changed);
    pthread_mutex_unlock(&state_lock);
    return NULL;
}

static void *receiver_fn(void *arg) {
    (void)arg;
    pthread_mutex_lock(&state_lock);
    while (!is_ready) {
        printf("B: not ready, I sleep\n");
        pthread_cond_wait(&state_changed, &state_lock);
    }
    printf("B: I read \"%s\"\n", payload);
    pthread_mutex_unlock(&state_lock);
    return NULL;
}

int main(void) {
    pthread_t t_sender, t_receiver;
    pthread_create(&t_receiver, NULL, receiver_fn, NULL);
    pthread_create(&t_sender, NULL, sender_fn, NULL);
    pthread_join(t_sender, NULL);
    pthread_join(t_receiver, NULL);
    return 0;
}
