#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    while (1) {
        printf("请输入一个成绩：");
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        bool out_of_range = score < 0 || score > 100;
        if (!out_of_range) {
            break;
        }
        printf("成绩要在 0 到 100 之间，请再输一遍。\n");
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
