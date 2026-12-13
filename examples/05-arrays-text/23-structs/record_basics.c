#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};
    struct student b = a;
    b.score = 88;
    printf("%s：%d\n", a.name, a.score);
    printf("%s：%d\n", b.name, b.score);
    return 0;
}
