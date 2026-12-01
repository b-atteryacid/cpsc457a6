#include "baboon.h"
//#include "vine.h"
//#include <unistd.h>

void* babthread(void* arg) {
    struct baboon* bab = (struct baboon*)arg;

    while(!bab->mount){} //TODO change busy wait
    //mount(&b->v,bab);
    //sleep(1);
    //dismount(&b->v,bab);
}
