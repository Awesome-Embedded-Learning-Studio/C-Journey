#include <stdio.h>

#define MAX_SCORES 100

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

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

    struct ScoreSummary summary = summarize(scores, count);

    printf("总分 %d，最高分 %d，平均分 %.2f\n", summary.sum, summary.max, summary.average);

    return 0;
}
