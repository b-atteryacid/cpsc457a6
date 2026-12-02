#include <stdio.h>
#include "runner.h"
#include <stdlib.h>

int main(int argc, char* argv[]) {

    if(argc != 3) {
        printf("%d arguments provided, 2 required\n", argc-1);
        return -1;
    }

    // number per side!
    int baboonNum;
    // max vine capacity
    int capacity;

    sscanf(argv[1],"%d",&baboonNum);
    sscanf(argv[2],"%d",&capacity);

    if(baboonNum <= 0 || capacity <= 0) {
        printf("The number of baboons per side and the vine capacity must be at least 1\n");
        return -1;
    }

    printf("Running with %d baboons and %d vine capacity\n",baboonNum,capacity);

    struct vine v;
    initVine(&v,baboonNum,capacity);

    struct baboon* leftBabs = malloc(sizeof(struct baboon) * baboonNum);
    struct baboon* rightBabs = malloc(sizeof(struct baboon) * baboonNum);

    int leftNum = 0;
    int rightNum = 0;

    // initialize to known state, give sequential ids
    for(int i = 0; i < baboonNum; i++) {
        initBaboon(&leftBabs[i],&v,LEFT, i*2);
        initBaboon(&rightBabs[i],&v,RIGHT, i*2+1);
    }

    // baboons make direction announcements
    // organized in groups like this to prevent starvation from one side hogging the vine
    while(leftNum < baboonNum || rightNum < baboonNum) {
        for(int i = 0; i < baboonNum/2 && leftNum < baboonNum; i++) {
            announce(&v,&leftBabs[i]);
            leftNum++;
        }

        for(int i = 0; i < baboonNum/2 && rightNum < baboonNum; i++) {
            announce(&v,&rightBabs[i]);
            rightNum++;
        }
    }


    // begin sending baboons
    int babsSent = 0;
    printf("\n\n\nSTARTING =======================\n\n\n");

    // while there are still baboons
    while(leftNum>0 || rightNum>0) {
        if(v.changing) {
            printf("Waiting to change direction to the %s...\n", v.dir == RIGHT ? "left":"right");
            // wait for all baboons to clear the vine
            while(v.baboons > 0) {}
            printf("Changing to the %s!\n",v.dir == RIGHT ? "left":"right");
            v.dir = !v.dir;
            v.changing = false;
        }

        // until we need to change direction
        while(!v.changing) {

            // for each announcement, if it matches, send baboon (waiting for capacity semaphore)
            // if it doesnt match current vine dir, wait until changed
            if(v.dir == LEFT) {
                if(leftNum > 0 && v.wantDirs[babsSent] == LEFT) {
                    mount(&v,&leftBabs[baboonNum-leftNum]);
                    leftNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
            if(v.dir == RIGHT) {
                if(rightNum > 0 && v.wantDirs[babsSent] == RIGHT) {
                    mount(&v,&rightBabs[baboonNum-rightNum]);
                    rightNum--;
                    babsSent++;
                } else {
                    v.changing = true;
                }
            }
        } // while not changing
    } // while there are baboons

    // make sure all baboons made it
    for (int i = 0; i < baboonNum; i++) {
        pthread_join(leftBabs[i].threadid,NULL);
        pthread_join(rightBabs[i].threadid,NULL);
    }

    printf("Finished\n");
    return 0;
}
