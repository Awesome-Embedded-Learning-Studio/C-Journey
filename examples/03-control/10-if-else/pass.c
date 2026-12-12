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
    if (score >= 60) {
        printf("%d 分，及格了。\n", score);
    } else {
        printf("%d 分，没及格。\n", score);
    }
    return 0;
}
