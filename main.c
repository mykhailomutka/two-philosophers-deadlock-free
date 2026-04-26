#include <stdio.h>
#include <pthread.h>
#include <unistd.h>


#define NUM_PHILOSOPHERS 2
#define ROUNDS 5

pthread_mutex_t forks[2];

void think(int id) {
    printf("phil %d is thinking\n", id);
    usleep(200000);
}

void eat(int id) {
    printf("phil %d is eating\n", id);
    usleep(200000);
}

void* philosopher(void* arg) {
    int id = *(int*)arg;
    int left = id;
    int right = (id + 1) % NUM_PHILOSOPHERS;

    int round = 0;
    for (; round < ROUNDS; round++) {
        think(id);

        int first = left < right ? left : right;
        int second = left < right ? right : left;

        pthread_mutex_lock(&forks[first]);
        printf("phil %d picked up fork %d\n", id, first);

        pthread_mutex_lock(&forks[second]);
        printf("phil %d picked up fork %d\n", id, second);

        eat(id);

        pthread_mutex_unlock(&forks[second]);
        printf("phil %d put down fork %d\n", id, second);

        pthread_mutex_unlock(&forks[first]);
        printf("phil %d put down fork %d\n", id, first);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_PHILOSOPHERS];
    int ids[NUM_PHILOSOPHERS];


    int i = 0;
    for (; i < NUM_PHILOSOPHERS; i++) {
        if (pthread_mutex_init(&forks[i], NULL) != 0) {
            perror("pthread_mutex_init failed");
            return 1;
        }
    }

    i = 0;
    for (; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        if (pthread_create(&threads[i], NULL, philosopher, &ids[i]) != 0) {
            perror("pthread_create failed");
            return 1;
        }
    }

    i = 0;
    for (; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(threads[i], NULL);
    }

    i = 0;
    for (; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&forks[i]);
    }

    return 0;
}