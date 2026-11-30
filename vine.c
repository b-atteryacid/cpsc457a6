#include "vine.h"
#include <stdlib.h>

bool announce(struct vine* v, struct baboon* b) {
    if(v->wantDirsLen >= v->maxWantDirs) {
        return false;
    }

    v->wantDirs[v->wantDirsLen] = b->dir;
    v->wantDirsLen++;
}


bool initVine(struct vine* v, int baboonsPerSide, int cap) {
    v->wantDirs = malloc(sizeof(struct baboon) * baboonsPerSide * 2);
    v->wantDirsLen = 0;
    v->maxWantDirs = baboonsPerSide * 2;
    v->capacity = cap;
    v->baboons = 0;
    v->dir = RIGHT;
    v->changing = false;
    v->secure = true;
    initSem(&v->s,cap);
}
