#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};
    struct student b = {"Han Meimei", 88};
    struct student c = {"Wang Fang", 95};

    printf("%s 考了 %d 分\n", a.name, a.score);
    printf("%s 考了 %d 分\n", b.name, b.score);
    printf("%s 考了 %d 分\n", c.name, c.score);

    b.score = 90;
    printf("改过 b 以后，a 还是 %d 分\n", a.score);

    return 0;
}
