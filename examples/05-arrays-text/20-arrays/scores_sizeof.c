#include <stdio.h>

int main(void) {
    int scores[] = {88, 92, 79, 95, 61};

    printf("整个数组占 %zu 字节\n", sizeof scores);
    printf("一个元素占 %zu 字节\n", sizeof scores[0]);
    printf("元素个数 %zu\n", sizeof scores / sizeof scores[0]);

    return 0;
}
