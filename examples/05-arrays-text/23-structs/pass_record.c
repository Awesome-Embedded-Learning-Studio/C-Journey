#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void add_ten(struct student s) {
    s.score = s.score + 10;
    printf("函数里 %s 变成 %d 分\n", s.name, s.score);
}

int main(void) {
    struct student a = {"Li Lei", 92};

    add_ten(a);
    printf("main 里 %s 还是 %d 分\n", a.name, a.score);

    return 0;
}
