#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define PHILOSOPHERS 5

pthread_mutex_t chopsticks[PHILOSOPHERS];   //One chopstick between each pair

pthread_mutex_t orderLock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t orderCond = PTHREAD_COND_INITIALIZER;
int nextIndex = 0;

int tPhilosophers = 0;

int waiting() { //Returns the amount of time a philosopher will spend eating/thinking
    return (rand() % 500 + 1) * 1000; //Returns a number between 1 and 500
}
void checkSticks(int index) {
    pthread_mutex_lock(&orderLock);

    while (nextIndex != index) {    //Not its turn, goes to sleep
        pthread_cond_wait(&orderCond, &orderLock);
    }

    pthread_mutex_unlock(&orderLock);
}
void passSticks(int index) {
    pthread_mutex_lock(&orderLock);

    nextIndex = (index + 1) % tPhilosophers;    //Updates nextIndex for next thread's turn
    pthread_cond_broadcast(&orderCond);

    pthread_mutex_unlock(&orderLock);
}


void thinking() {
    usleep(waiting());
}
void pickUpChopsticks(int threadIndex) {
    int left = threadIndex;
    int right = (threadIndex + 1) % tPhilosophers;

    pthread_mutex_lock(&chopsticks[left]);
    printf("Philosopher %d: picked up LEFT chopstick %d\n", threadIndex, left);

    pthread_mutex_lock(&chopsticks[right]);
    printf("Philosopher %d: picked up RIGHT chopstick %d\n", threadIndex, right);
}
void eating() {
    usleep(waiting());
}
void putDownChopsticks(int threadIndex) {
    int left = threadIndex;
    int right = (threadIndex + 1) % tPhilosophers;

    pthread_mutex_unlock(&chopsticks[left]);
    pthread_mutex_unlock(&chopsticks[right]);

    printf("Philosopher %d: put down both chopsticks\n", threadIndex);
}

void *philosopherThread(void *pVoid) {
    int index = *(int *)pVoid;  // Extract the philosopher index

    printf("Philosopher %d is thinking\n", index);
    thinking();

    checkSticks(index);         //Checks to see if it's its turn to eat
    pickUpChopsticks(index);

    printf("Philosopher %d is eating\n", index);
    eating();

    putDownChopsticks(index);
    passSticks(index);

    return NULL;
}

void creatPhilosophers(int nthreads) {
    pthread_t *threads = malloc(sizeof(pthread_t) * nthreads);
    int *indices = malloc(sizeof(int) * nthreads);

    if (!threads || !indices) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // Create the threads
    for (int i = 0; i < nthreads; i++) {
        indices[i] = i;  // Store thread index
        if (pthread_create(&threads[i], NULL, philosopherThread, &indices[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < nthreads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("%d threads have been completed/joined successfully!\n", nthreads);

    free(threads);
    free(indices);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <num_threads>\n", argv[0]);
        return 1;
    }

    int nthreads = atoi(argv[1]);
    tPhilosophers = nthreads;
    if (nthreads <= 0) {
        printf("Number of threads must be positive.\n");
        return 1;
    }

    for (int i = 0; i < nthreads; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    } 

    creatPhilosophers(nthreads);

    for (int i = 0; i < nthreads; i++) {
        pthread_mutex_destroy(&chopsticks[i]);
    }

    return 0;
}