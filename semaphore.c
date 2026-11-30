#include "semaphore.h"


void acquire(struct Semaphore* s, pthread_t t) {
    pthread_mutex_t mut;
    if(s->count <= 0) {
        pthread_cond_wait(&s->cond,&mutex);
        if(s->qNum <= s->maxQ) {
                s->q[s->qNum++] = t;
        }
    }
    s->count--;
}

void release(struct Semaphore* s, pthread_t t) {
    s->count++;
    if(s->qNum > 0) {
        pthread_t qt = s->q[0];
        //pthread_cond_signal(); //TODO

        //rem from queue
        for(int i = 0; i < s->qNum-1; i++) {
            s->q[i] = s->q[i+1];
        }
        s->qNum--;

    }


}
