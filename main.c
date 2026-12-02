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
        initBaboon(&leftBabs[i],&v,LEFT, i*2);
        initBaboon(&rightBabs[i],&v,RIGHT, i*2+1);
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
                if(leftNum > 0 && v.wantDirs[babsSent] == LEFT) {
                    mount(&v,&leftBabs[leftNum-1]);
                    leftNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
            if(v.dir == RIGHT) {
                if(rightNum > 0 && v.wantDirs[babsSent] == RIGHT) {
                    mount(&v,&rightBabs[rightNum-1]);
                    rightNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
        }

        if(babsSent >= baboonNum*2) {
            while(v.baboons > 0) {}
            break;
        }

        if(v.changing) {
            printf("Waiting to change direction to the %s...\n", v.dir == RIGHT ? "left":"right");
            while(v.baboons > 0) {}
            printf("Changing to the %s!\n",v.dir == RIGHT ? "left":"right");
            v.dir = !v.dir;
            v.changing = false;
        }
    }

    printf("Finished\n");
    return 0;
}
