#include "vine.h"
#include <stdlib.h>
#include <stdio.h>
#include "baboon.h"

bool initVine(struct vine* v, int baboonsPerSide, int cap) {
    v->wantDirs = malloc(sizeof(bool) * baboonsPerSide * 2);
    v->wantDirsLen = 0;
    v->maxWantDirs = baboonsPerSide * 2;
    v->capacity = cap;
    v->baboons = 0;
    v->dir = RIGHT;
    v->changing = false;
    v->secure = true;
    initSem(&v->s,cap);
    initSem(&v->wantDirsQS,1);
    initSem(&v->baboonCountS,1);
    return true;
}

int numOnVine(struct vine* v) {
    return v->capacity - v->s.count;
}
