#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *philosopherThread(void *pVoid) {
    int index = *(int *)pVoid;  // Extract the philosopher index
    printf("This is philosopher %d\n", index);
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
    if (nthreads <= 0) {
        printf("Number of threads must be positive.\n");
        return 1;
    }

    creatPhilosophers(nthreads);

    return 0;
}