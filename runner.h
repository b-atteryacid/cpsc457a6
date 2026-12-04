#include "vine.h"
#include "baboon.h"

bool initVine(struct vine* v, int baboonsPerSide, int cap);
bool mount(struct vine* v, struct baboon* b);
bool dismount(struct vine* v, struct baboon* b);
bool announce(struct vine* v, struct baboon* b);
bool popAnnouncement(struct vine* v);
