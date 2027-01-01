
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>  // FIX: Added for time()

#define NUM_READERS 10
#define NUM_WRITERS 10
#define NUM_READS 10
#define NUM_WRITES 10

int var = 0;
int resource_count = 0;
int waiting_readers = 0;  // FIX: Track waiting readers

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition_read = PTHREAD_COND_INITIALIZER;
pthread_cond_t condition_write = PTHREAD_COND_INITIALIZER;

void *reader(void *arg);
void *writer(void *arg);

// FIX: Removed unused command-line arguments
int main(void) {

    int readerNum[NUM_READERS];
    int writerNum[NUM_WRITERS];

    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];

    srandom((unsigned int)time(NULL));

    // Create reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        readerNum[i] = i;
        pthread_create(&readers[i], NULL, reader, &readerNum[i]);
    }

    // Create writer threads
    for (int i = 0; i < NUM_WRITERS; i++) {
        writerNum[i] = i;
        pthread_create(&writers[i], NULL, writer, &writerNum[i]);
    }

    // Wait for reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(readers[i], NULL);
    }

    // Wait for writer threads
    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writers[i], NULL);
    }

    return 0;
}

void *reader(void *arg) {

    int id = *(int *)arg;
    int i;

    for (i = 0; i < NUM_READS; i++) {

        // FIX: Random delay before each read attempt
        usleep(1000 * (random() % NUM_READERS + NUM_WRITERS));

        pthread_mutex_lock(&mutex);
            // FIX: Handle the waiting readers
            waiting_readers++;
            while (resource_count == -1) {
                pthread_cond_wait(&condition_read, &mutex);
            }
            waiting_readers--;
            resource_count++;
        pthread_mutex_unlock(&mutex);

        printf("The value is %d and reader %d is reading it. Number of active readers: %d.\n", var, id, resource_count);

        pthread_mutex_lock(&mutex);
            resource_count--;
            if (resource_count == 0 && waiting_readers == 0) {
                pthread_cond_signal(&condition_write);
            }
        pthread_mutex_unlock(&mutex);
    }

    // FIX: Proper thread termination
    return NULL;
}

void *writer(void *arg) {

    int id = *(int *)arg;
    int i;

    for (i = 0; i < NUM_WRITES; i++) {

        // FIX: Random delay before each write attempt
        usleep(1000 * (random() % NUM_READERS + NUM_WRITERS));

        pthread_mutex_lock(&mutex);
            // FIX: Handle the case of waiting readers
            while (resource_count != 0 || waiting_readers > 0) {
                pthread_cond_wait(&condition_write, &mutex);
            }
            resource_count = -1;
        pthread_mutex_unlock(&mutex);

        var = random() % 100;
        printf("The value is %d and writer %d is writing it. Number of active readers: %d.\n", var, id, resource_count);

        pthread_mutex_lock(&mutex);
            resource_count = 0;
            if (waiting_readers > 0) {
                pthread_cond_broadcast(&condition_read);
            } else {
                pthread_cond_signal(&condition_write);
            }
        pthread_mutex_unlock(&mutex);
    }

    // FIX: Proper thread termination
    return NULL;
}
