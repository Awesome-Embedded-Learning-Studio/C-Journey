#include <stdio.h>

int main(void) {
    int age = 20;
    int* p = &age;

    printf("age 占 %zu 个字节，p 占 %zu 个字节\n", sizeof(age), sizeof(p));
    printf("age 的地址是 %p\n", (void*)&age);
    printf("p 自己的地址是 %p\n", (void*)&p);
    return 0;
}
