#include <stdio.h>

int main(void) {
    int scores[3] = {7, 8, 9};
    int* p = scores;

    printf("p     是 %p\n", (void*)p);
    printf("p + 2 是 %p\n", (void*)(p + 2));
    return 0;
}
