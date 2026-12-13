#include <stdio.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Han Meimei", 88}, {"Jim Green", 74}, {"Lily King", 95}};
    int length = sizeof(class) / sizeof(class[0]);

    FILE* f = fopen("my_class.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    for (int i = 0; i < length; i = i + 1) {
        fprintf(f, "%s %d\n", class[i].name, class[i].score);
    }

    fclose(f);
    printf("%d 条成绩已经写进 my_class.txt\n", length);
    return 0;
}
