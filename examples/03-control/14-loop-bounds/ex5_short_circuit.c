#include <stdio.h>

int witness(void) {
    printf("右边跑过了。\n");
    return 1;
}

int main(void) {
    int score = 0;
    int got = 0;
    printf("请输入成绩：");
    got = scanf("%d", &score);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    printf("&& 这一关开始。\n");
    if (score >= 60 && witness()) {
        printf("及格，两关都过了。\n");
    } else {
        printf("不及格。\n");
    }
    printf("|| 这一关开始。\n");
    if (score < 60 || witness()) {
        printf("这一关过去了。\n");
    }
    return 0;
}
