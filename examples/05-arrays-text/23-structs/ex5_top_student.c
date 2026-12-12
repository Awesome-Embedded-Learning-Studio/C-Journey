#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    int top = 0;
    for (int i = 1; i < count; i = i + 1) {
        if (class[i].score > class[top].score) {
            top = i;
        }
    }
    printf("成绩最高的是 %s，%d 分\n", class[top].name, class[top].score);
    return 0;
}
