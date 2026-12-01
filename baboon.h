//#include "vine.h"
#include <pthread.h>
struct baboon {
    bool dir;
    int id;
    bool mount;
    pthread_t threadid;
 //   struct vine* v;
};

void* babthread(void* arg);

