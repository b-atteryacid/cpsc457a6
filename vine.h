#include "baboon.h"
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
};


bool mount(struct vine* v, struct baboon* b);
bool dismount(struct vine* v, struct baboon* b);
bool announce(struct vine* v, struct baboon* b);
