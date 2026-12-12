#include <stdio.h>

int witness(void) {
    printf("右边跑过了。\n");
    return 1;
}

int main(void) {
    int score = 0;
    printf("请输入一个成绩：");
    if (scanf("%d", &score) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    printf("&& 这一关开始。\n");
    if (score >= 60 && witness()) {
        printf("及格，右边也到场了。\n");
    }
    printf("|| 这一关开始。\n");
    if (score < 60 || witness()) {
        printf("这条路走得通。\n");
    }
    return 0;
}
