#include "semaphore.h"

void initSem(struct Semaphore* s, int count) {
    pthread_mutex_init(&s->mut,NULL);
    pthread_cond_init(&s->cond,NULL);
    sem->count = count;
}

void acquire(struct Semaphore* s, pthread_t t) {
    pthread_mutex_lock(&s->mut);
    if(s->count == 0) {
        pthread_cond_wait(&s->cond,&s->mut);
    }
    s->count--;
    pthread_mutex_unlock(&s->mut);
}

void release(struct Semaphore* s, pthread_t t) {
    pthread_mutex_lock(&s->mutex);
    s->count++;

    pthread_cond_signal(&s->cond);
    pthread_mutex_unlock(&s->mut);

}
