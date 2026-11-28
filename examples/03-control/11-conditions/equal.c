#include <stdio.h>

int main(void) {
    int score = 0;
    int pass = 60;

    printf("请输入分数：\n");
    if (scanf("%d", &score) != 1) {
        printf("没有读到数字。\n");
        return 1;
    }

    if (score == pass) {
        printf("%d 分刚好踩在及格线上。\n", score);
    } else {
        printf("%d 分不在及格线上。\n", score);
    }

    return 0;
}
