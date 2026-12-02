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

    struct Semaphore baboonCountS;
};

#define RIGHT true
#define LEFT false

bool initVine(struct vine* v, int baboonsPerSide, int cap);
int numOnVine(struct vine* v);
