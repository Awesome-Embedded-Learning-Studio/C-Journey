#include <stdio.h>

int main(void) {
    int score = 60;
    score += 15;
    printf("加上 15 分，score 是 %d\n", score);
    score -= 25;
    printf("扣掉 25 分，score 是 %d\n", score);
    score *= 2;
    printf("乘上 2，score 是 %d\n", score);
    score /= 4;
    printf("除以 4，score 是 %d\n", score);
    score %= 7;
    printf("对 7 取余，score 是 %d\n", score);
    return 0;
}
