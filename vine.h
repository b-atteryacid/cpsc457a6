#include "semaphore.h"

struct vine {

    int capacity;
    volatile int baboons;
    bool dir;
    bool changing;

    bool *wantDirs;
    int wantDirsLen;

    int maxWantDirs;

    struct Semaphore s;

    struct Semaphore wantDirsQS;

    struct Semaphore baboonCountS;
};

#define RIGHT true
#define LEFT false

bool initVine(struct vine* v, int baboonsPerSide, int cap);
int numOnVine(struct vine* v);
