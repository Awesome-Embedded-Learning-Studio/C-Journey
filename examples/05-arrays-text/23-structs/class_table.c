#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
