/*
 * parking.c - Bounded resource pool (3 slots for 6 vehicles) using a counting semaphore.
 * Build: gcc -Wall -pthread -o parking parking.c
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define TOTAL_SPOTS 3
#define TOTAL_CARS 6

static sem_t free_spots;
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;
static int occupied = 0;

static void update_occupancy(long car_id, int delta, const char *action) {
    pthread_mutex_lock(&log_lock);
    occupied += delta;
    printf("car %ld %s (inside: %d)\n", car_id, action, occupied);
    pthread_mutex_unlock(&log_lock);
}

static void *vehicle_routine(void *arg) {
    long car_id = (long)arg;
    sem_wait(&free_spots);

    update_occupancy(car_id, +1, "enters");
    sleep(1);
    update_occupancy(car_id, -1, "leaves");

    sem_post(&free_spots);
    return NULL;
}

int main(void) {
    sem_init(&free_spots, 0, TOTAL_SPOTS);

    pthread_t cars[TOTAL_CARS];
    for (long idx = 0; idx < TOTAL_CARS; idx++)
        pthread_create(&cars[idx], NULL, vehicle_routine, (void *)(idx + 1));
    for (int idx = 0; idx < TOTAL_CARS; idx++)
        pthread_join(cars[idx], NULL);

    sem_destroy(&free_spots);
    return 0;
}
