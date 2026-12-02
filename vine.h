#include "semaphore.h"

struct vine {

    int capacity;
    int baboons;
    bool dir;
    bool changing;
    bool secure;

    bool *wantDirs;
    int wantDirsLen;

    int maxWantDirs;

    struct Semaphore s;

    struct Semaphore wantDirsQS;
};

#define RIGHT true
#define LEFT false

bool initVine(struct vine* v, int baboonsPerSide, int cap);
