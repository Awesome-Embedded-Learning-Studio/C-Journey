#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个整数：");
    got = scanf("%d", &score);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    printf("收到了 %d，程序接着往下走。\n", score);
    return 0;
}
