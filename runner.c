#include "runner.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void* babthread(void* arg) {
    struct baboon* bab = (struct baboon*)arg;

    sleep(1);
    dismount(bab->v,bab);

    return NULL;
}

bool announce(struct vine* v, struct baboon* b) {
    if(v->wantDirsLen >= v->maxWantDirs) {
        return false;
    }

    acquire(&v->wantDirsQS);

    v->wantDirs[v->wantDirsLen] = b->dir;
    v->wantDirsLen++;

    release(&v->wantDirsQS);
    printf("Baboon %d announced %s\n",b->id, b->dir == LEFT ? "left" : "right");
    return true;
}

bool popAnnouncement(struct vine* v) {
    if(v->wantDirsLen <= 0) {
        return false;
    }

    acquire(&v->wantDirsQS);

    for(int i = 0; i < v->wantDirsLen-1; i++) {
        v->wantDirs[i] = v->wantDirs[i+1];
    }
    v->wantDirsLen--;

    release(&v->wantDirsQS);
    return true;
}


bool mount(struct vine* v, struct baboon* b) {
    acquire(&v->s);
    acquire(&v->baboonCountS);
    v->baboons++;
    printf("Baboon %d mounted going %s! (%d on the vine)\n",b->id, b->dir == LEFT ? "left" : "right",v->baboons);
    release(&v->baboonCountS);
    pthread_create(&b->threadid,NULL,babthread,b);
    return true;

}
bool dismount(struct vine* v, struct baboon* b) {
    acquire(&v->baboonCountS);
    v->baboons--;

    printf("Baboon %d dismounted on the %s! (%d on the vine)\n",b->id, b->dir == LEFT ? "left" : "right",v->baboons);
    release(&v->baboonCountS);
    release(&v->s);
    return true;
}
