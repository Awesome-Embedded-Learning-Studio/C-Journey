#include <stdio.h>

int main(void) {
    int age = 20;

    printf("age 装的是 %d\n", age);
    printf("age 的地址是 %p\n", (void*)&age);
    printf("一个 int 占 %zu 个字节\n", sizeof(int));
    return 0;
}
