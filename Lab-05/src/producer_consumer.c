#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#define LIMIT 20
int x;
sem_t empty, full;
void *producer(void *arg) {
    for(int i=0;i<LIMIT;i++) {
        sem_wait(&empty);
        x=i;
        sem_post(&full);
    }
    return NULL;
}
void *consumer(void *arg) {
    for(int i=0;i<LIMIT;i++) {
        sem_wait(&full);
        printf("%d\n",x);
        sem_post(&empty);
    }
    return NULL;
}
int main(void) {
    pthread_t p,c;
    sem_init(&empty,0,1); sem_init(&full,0,0);
    pthread_create(&p,NULL,producer,NULL);
    pthread_create(&c,NULL,consumer,NULL);
    pthread_join(p,NULL); pthread_join(c,NULL);
    sem_destroy(&empty); sem_destroy(&full);
    return 0;
}
