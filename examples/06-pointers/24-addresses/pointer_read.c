#include <stdio.h>

int main(void) {
    int age = 25;
    int* p = &age;

    printf("&age 是 %p\n", (void*)&age);
    printf("p 里装着 %p\n", (void*)p);
    printf("p 自己住在 %p，占 %zu 个字节\n", (void*)&p, sizeof(p));
    printf("*p 读出来是 %d\n", *p);

    return 0;
}
