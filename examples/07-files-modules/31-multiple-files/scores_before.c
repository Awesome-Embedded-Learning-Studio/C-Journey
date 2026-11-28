#include <stdio.h>

#define MAX_SCORES 100

int main(void) {
    FILE* fp = fopen("numbers.txt", "r");

    if (fp == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    int scores[MAX_SCORES];
    int count = 0;

    while (count < MAX_SCORES && fscanf(fp, "%d", &scores[count]) == 1) {
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("numbers.txt 里一个数也没读到\n");
        return 1;
    }

    int sum = 0;
    int best = scores[0];

    for (int i = 0; i < count; i++) {
        sum = sum + scores[i];
        if (scores[i] > best) {
            best = scores[i];
        }
    }

    double mean = (double)sum / count;

    printf("总分 %d，最高分 %d，平均分 %.2f\n", sum, best, mean);

    return 0;
}
