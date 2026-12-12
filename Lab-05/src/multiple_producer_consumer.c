#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#define LIMIT 20
#define PRODUCERS 3
#define CONSUMERS 3
int x, next_value = 0, consumed = 0;
sem_t empty, full, producer_mutex, consumer_mutex;
void *producer(void *arg) {
    while (1) {
        sem_wait(&producer_mutex);
        if (next_value >= LIMIT) { sem_post(&producer_mutex); break; }
        sem_wait(&empty);
        x = next_value++;
        sem_post(&full);
        sem_post(&producer_mutex);
    }
    return NULL;
}
void *consumer(void *arg) {
    while (1) {
        sem_wait(&consumer_mutex);
        if (consumed >= LIMIT) { sem_post(&consumer_mutex); break; }
        sem_wait(&full);
        printf("%d\n", x);
        consumed++;
        sem_post(&empty);
        sem_post(&consumer_mutex);
    }
    return NULL;
}
int main(void) {
    pthread_t producers[PRODUCERS], consumers[CONSUMERS];
    sem_init(&empty,0,1); sem_init(&full,0,0);
    sem_init(&producer_mutex,0,1); sem_init(&consumer_mutex,0,1);
    for(int i=0;i<CONSUMERS;i++) pthread_create(&consumers[i],NULL,consumer,NULL);
    for(int i=0;i<PRODUCERS;i++) pthread_create(&producers[i],NULL,producer,NULL);
    for(int i=0;i<PRODUCERS;i++) pthread_join(producers[i],NULL);
    for(int i=0;i<CONSUMERS;i++) pthread_join(consumers[i],NULL);
    sem_destroy(&empty); sem_destroy(&full);
    sem_destroy(&producer_mutex); sem_destroy(&consumer_mutex);
    return 0;
}
