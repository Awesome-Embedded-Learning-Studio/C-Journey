#include <stdio.h>

int main(void) {
    int score = 0;

    printf("请输入分数：\n");
    if (scanf("%d", &score) != 1) {
        printf("没有读到数字。\n");
        return 1;
    }

    if (score >= 60 && score <= 100) {
        printf("%d 分落在 60 到 100 之间。\n", score);
    } else {
        printf("%d 分不落在 60 到 100 之间。\n", score);
    }

    return 0;
}
