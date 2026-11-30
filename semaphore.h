#include <pthread.h>

struct Semaphore {
  int count;
  pthread_mutex_t mut;
  pthread_cond_t cond;
};


void acquire(struct Semaphore* s);
void release(struct Semaphore* s);
void initSem(struct Semaphore* s, int count);
