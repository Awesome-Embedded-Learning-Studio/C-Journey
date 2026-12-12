#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void add_five(struct student s) {
    s.score = s.score + 5;
}

int main(void) {
    struct student a = {"Li Lei", 92};
    add_five(a);
    printf("函数跑完，%s 的成绩是 %d\n", a.name, a.score);
    return 0;
}
