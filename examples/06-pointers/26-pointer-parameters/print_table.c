#include <stdio.h>

struct student {
    char name[20];
    int score;
};

void print_table(const struct student* class, int length) {
    for (int i = 0; i < length; i = i + 1) {
        printf("%10s：%d\n", class[i].name, class[i].score);
    }
}

int main(void) {
    struct student class[3] = {{"Li Lei", 78}, {"Wang Fang", 92}, {"Chen Lin", 85}};

    print_table(class, 3);
    return 0;
}
