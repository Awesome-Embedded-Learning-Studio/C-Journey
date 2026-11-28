#include <stdio.h>

#include "stats.h"

int main(void) {
    int scores[5] = {88, 92, 79, 95, 61};
    struct ScoreSummary summary = summarize(scores, 5);

    printf("总分 %d\n", summary.sum);
    printf("最高分 %d\n", summary.max);
    printf("平均分 %.1f\n", summary.average);

    return 0;
}
