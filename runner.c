#include "runner.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void* babthread(void* arg) {
    struct baboon* bab = (struct baboon*)arg;

    printf("running baboon thread!\n");
    announce(bab->v,bab);
    while(!bab->mount){} //TODO change busy wait
    printf("mounting baboon!\n");
    mount(bab->v,bab);
    sleep(1);
    dismount(bab->v,bab);
}

bool announce(struct vine* v, struct baboon* b) {
    if(v->wantDirsLen >= v->maxWantDirs) {
        return false;
    }

    acquire(&v->wantDirsQS);

    v->wantDirs[v->wantDirsLen] = b->dir;
    v->wantDirsLen++;

    release(&v->wantDirsQS);
    printf("baboon announced %s\n",b->dir == LEFT ? "left" : "right");
    return true;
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
