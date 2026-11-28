#include <stdio.h>

int main(void) {
    int age = 25;

    printf("age 的值是 %d\n", age);
    printf("age 占 %zu 个字节\n", sizeof(age));
    printf("age 的地址是 %p\n", (void*)&age);

    return 0;
}
