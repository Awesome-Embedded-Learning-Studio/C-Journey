/* 练习参考答案：max_of 交回两个数里大的那一个，并列时交回前一个 */
#include <stdio.h>

int max_of(int a, int b) {
    if (a >= b) {
        return a;
    }
    return b;
}

int main(void) {
    printf("max_of(87, 95) 是 %d\n", max_of(87, 95));
    printf("max_of(92, 92) 是 %d\n", max_of(92, 92));
    printf("max_of(78, 61) 是 %d\n", max_of(78, 61));
    return 0;
}
