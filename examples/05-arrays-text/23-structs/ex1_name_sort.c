#include <stdio.h>
#include <string.h>

struct student {
    char name[20];
    int score;
};

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};
    int count = sizeof(class) / sizeof(class[0]);
    for (int i = 0; i < count - 1; i = i + 1) {
        int first = i;
        for (int j = i + 1; j < count; j = j + 1) {
            if (strcmp(class[j].name, class[first].name) < 0) {
                first = j;
            }
        }
        struct student temp = class[i];
        class[i] = class[first];
        class[first] = temp;
    }
    for (int i = 0; i < count; i = i + 1) {
        printf("%10s %d\n", class[i].name, class[i].score);
    }
    return 0;
}
