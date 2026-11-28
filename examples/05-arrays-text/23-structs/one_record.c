#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};

    printf("姓名：%s\n", a.name);
    printf("分数：%d\n", a.score);

    a.score = 96;
    printf("改过以后：%d 分\n", a.score);

    return 0;
}
