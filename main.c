#include <stdio.h>
#include "runner.h"
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if(argc != 3) {
        printf("%d arguments provided, 2 required\n", argc-1);
        return -1;
    }
    int baboonNum;
    int capacity;

    sscanf(argv[1],"%d",&baboonNum);
    sscanf(argv[2],"%d",&capacity);

    if(baboonNum <= 0 || capacity <= 0) {
        printf("The number of baboons and the vine capacity must be at least 1\n");
        return -1;
    }

    printf("%d baboons %d caps\n",baboonNum,capacity);

    struct vine v;
    initVine(&v,baboonNum,capacity);

    struct baboon* leftBabs = malloc(sizeof(struct baboon) * baboonNum);
    struct baboon* rightBabs = malloc(sizeof(struct baboon) * baboonNum);
    int leftNum = baboonNum;
    int rightNum = baboonNum;

    for(int i = 0; i < baboonNum; i++) {
        initBaboon(&leftBabs[i],&v,LEFT);
        initBaboon(&rightBabs[i],&v,RIGHT);
    }
    for(int i = 0; i < baboonNum; i++) {
        announce(&v,&leftBabs[i]);
    }
    for(int i = 0; i < baboonNum; i++) {
        announce(&v,&rightBabs[i]);
    }

    while(v.wantDirsLen < baboonNum*2){};
    int babsSent = 0;
    printf("\n\n\nSTARTING =======================\n\n\n");
    while(leftNum>0 || rightNum>0) {
        while(!v.changing) {
            if(v.dir == LEFT) {
                if(v.wantDirs[babsSent] == LEFT) {
                    printf("mounting left\n");
                    mount(&v,&leftBabs[leftNum-1]);
                    leftNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
            if(v.dir == RIGHT) {
                if(v.wantDirs[babsSent] == RIGHT) {
                    printf("mounting right\n");
                    mount(&v,&rightBabs[rightNum-1]);
                    rightNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
        }

        if(v.changing) {
            printf("waiting to change direction...\n");
            while(v.baboons > 0) {}
            printf("changing!!!!\n");
            v.dir = !v.dir;
            v.changing = false;
        }
    }

    return 0;
}
