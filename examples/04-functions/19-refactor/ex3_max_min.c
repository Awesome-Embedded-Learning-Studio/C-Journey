/* 练习参考答案：max_of 之外再配一个 min_of，六次调用都用同一格式印出来 */
#include <stdio.h>

int max_of(int a, int b) {
    if (a >= b) {
        return a;
    }
    return b;
}

int min_of(int a, int b) {
    if (a <= b) {
        return a;
    }
    return b;
}

int main(void) {
    printf("max_of(87, 95) 是 %d\n", max_of(87, 95));
    printf("min_of(87, 95) 是 %d\n", min_of(87, 95));
    printf("max_of(92, 92) 是 %d\n", max_of(92, 92));
    printf("min_of(92, 92) 是 %d\n", min_of(92, 92));
    printf("max_of(78, 61) 是 %d\n", max_of(78, 61));
    printf("min_of(78, 61) 是 %d\n", min_of(78, 61));
    return 0;
}
