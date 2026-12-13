#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    printf("排之前\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    for (int i = 0; i < count - 1; i = i + 1) {
        int biggest = i;
        for (int j = i + 1; j < count; j = j + 1) {
            if (class[j].score > class[biggest].score) {
                biggest = j;
            }
        }
        struct student temp = class[i];
        class[i] = class[biggest];
        class[biggest] = temp;
    }
    printf("排之后\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
