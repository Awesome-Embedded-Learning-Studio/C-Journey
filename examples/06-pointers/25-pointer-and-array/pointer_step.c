#include <stdio.h>

int main(void) {
    int scores[4] = {10, 20, 30, 40};
    char word[4] = "abc";
    int* p = scores;
    char* q = word;

    printf("p     是 %p\n", (void*)p);
    printf("p + 1 是 %p\n", (void*)(p + 1));
    printf("p + 2 是 %p\n", (void*)(p + 2));
    printf("p + 3 是 %p\n", (void*)(p + 3));
    printf("q     是 %p\n", (void*)q);
    printf("q + 1 是 %p\n", (void*)(q + 1));
    printf("q + 2 是 %p\n", (void*)(q + 2));
    return 0;
}
