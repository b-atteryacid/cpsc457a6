#include "vine.h"
#include <stdlib.h>
#include <stdio.h>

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

bool mount(struct vine* v, struct baboon* b) {
    acquire(&v->s);
        v->baboons++;
    printf("bab %d which is going %s mounted! there are now %d on the vine\n",b->id, b->dir == LEFT ? "left" : "right",v->baboons);

}
bool dismount(struct vine* v, struct baboon* b) {
    release(&v->s);
        v->baboons--;
    printf("bab %d which is going %s dismounted! there are now %d on the vine\n",b->id, b->dir == LEFT ? "left" : "right",v->baboons);

}
