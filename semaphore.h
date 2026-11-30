#include <pthread.h>

struct Semaphore {
  int count;
  pthread_t* q;
  int qNum;

  int maxQ;

  pthread_cond_t cond;

};


void acquire(struct Semaphore* s, pthread_t t);
void release(struct Semaphore* s, pthread_t t);
