#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "r");
    char name[32];
    int score;

    while (fscanf(fp, "%31s %d", name, &score) == 2) {
        printf("%s 的分数是 %d\n", name, score);
    }

    fclose(fp);

    return 0;
}
