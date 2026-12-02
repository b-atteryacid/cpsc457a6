#include "baboon.h"
//#include "vine.h"
//#include <unistd.h>
#include <stdio.h>

void initBaboon(struct baboon* bab, struct vine* v, bool dir, int id) {

    bab->dir = dir;
    bab->id = id;
    bab->mount = false;
    bab->v = v;
    printf("intiing baboon!!!\n");
    //bab->threadid = PTHREAD_NULL;
    // pthread_create(&bab->threadid,NULL,babthread,bab);

}
