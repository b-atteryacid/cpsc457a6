#include "vine.h"

bool announce(struct vine* v, struct baboon* b) {
    if(v->wantDirsLen >= v->maxWantDirs) {
        return false;
    }

    v->wantDirs[v->wantDirsLen] = b->dir;
    v->wantDirsLen++;
}
