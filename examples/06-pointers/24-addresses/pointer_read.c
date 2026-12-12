#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("p 里装的是 %p\n", (void*)p);
    printf("*p 取回来的是 %d\n", *p);
    return 0;
}
