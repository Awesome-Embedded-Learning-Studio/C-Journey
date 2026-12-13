#include <stdio.h>

int main(void) {
    int* p = NULL;

    printf("p 里装的是 %p\n", (void*)p);
    if (p != NULL) {
        printf("*p 取回来的是 %d\n", *p);
    } else {
        printf("p 什么都不指，*p 用不得\n");
    }
    return 0;
}
