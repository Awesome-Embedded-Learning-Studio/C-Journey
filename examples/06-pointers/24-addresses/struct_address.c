#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student a = {"Li Lei", 92};

    printf("a 住在 %p\n", (void*)&a);
    printf("a.name 住在 %p\n", (void*)&a.name);
    printf("a.score 住在 %p\n", (void*)&a.score);

    return 0;
}
