#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入一个成绩：");
    got = scanf("%d", &score);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (score < 0) {
        printf("成绩要在 0 到 100 之间，程序停下。\n");
        return 1;
    }
    if (score > 100) {
        printf("成绩要在 0 到 100 之间，程序停下。\n");
        return 1;
    }
    if (score >= 90) {
        printf("等级 A\n");
    } else if (score >= 80) {
        printf("等级 B\n");
    } else if (score >= 70) {
        printf("等级 C\n");
    } else {
        printf("等级 D\n");
    }
    return 0;
}
