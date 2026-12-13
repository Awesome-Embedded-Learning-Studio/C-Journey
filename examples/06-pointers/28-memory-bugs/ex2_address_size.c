#include <stdio.h>

int main(void) {
    int age = 20;

    printf("age 的地址是 %p\n", (void*)&age);
    printf("age 占 %zu 个字节\n", sizeof(age));
    return 0;
}
