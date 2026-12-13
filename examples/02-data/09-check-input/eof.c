#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个整数：");
    got = scanf("%d", &score);
    printf("scanf 交回来的是 %d\n", got);
    return 0;
}
