#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};

    printf("scores     交出来的是 %p\n", (void*)scores);
    printf("&scores[0] 交出来的是 %p\n", (void*)&scores[0]);
    printf("&scores[1] 交出来的是 %p\n", (void*)&scores[1]);
    printf("sizeof 量整排量的是 %zu 个字节\n", sizeof(scores));
    return 0;
}
