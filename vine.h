#include "semaphore.h"

struct vine {

    int capacity;

    volatile int baboons;
    // prevent race conditions while mounting/dismounting
    struct Semaphore baboonCountS;

    bool dir;
    bool changing;

    // queue for announced directions
    bool *wantDirs;
    int wantDirsLen;
    int maxWantDirs;
    // prevent race conditions while announcing
    struct Semaphore wantDirsQS;

    // main counting semaphore for vine
    struct Semaphore s;

};

#define RIGHT true
#define LEFT false

bool initVine(struct vine* v, int baboonsPerSide, int cap);
