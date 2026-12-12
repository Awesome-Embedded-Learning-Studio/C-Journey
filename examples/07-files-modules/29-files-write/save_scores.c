#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int length = sizeof(class) / sizeof(class[0]);

    FILE* f = fopen("scores.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    for (int i = 0; i < length; i = i + 1) {
        fprintf(f, "%s %d\n", class[i].name, class[i].score);
    }

    fclose(f);
    printf("%d 条成绩已经写进 scores.txt\n", length);
    return 0;
}
