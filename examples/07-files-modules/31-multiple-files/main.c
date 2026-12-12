#include <stdio.h>

struct ScoreSummary {
    int sum;
    int max;
    double average;
};

struct ScoreSummary summarize(int* scores, int count);

int main(void) {
    int scores[] = {72, 95, 60, 88, 45, 79, 91, 63, 87, 50};
    int count = 10;

    struct ScoreSummary report = summarize(scores, count);

    printf("人数：%d\n", count);
    printf("总分：%d\n", report.sum);
    printf("最高分：%d\n", report.max);
    printf("平均分：%.1f\n", report.average);
    return 0;
}
