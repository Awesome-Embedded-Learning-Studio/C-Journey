#include <stdio.h>

int read_score(void) {
    int score = 0;
    scanf("%d", &score);
    return score;
}

int sum_scores(int count) {
    int total = 0;
    for (int i = 0; i < count - 1; i++) {
        total += read_score();
    }
    return total;
}

int average(int total, int count) {
    return total / count;
}

int main(void) {
    printf("要算几门课的平均分：\n");
    int count = read_score();

    printf("把 %d 个分数用空格隔开：\n", count);
    int total = sum_scores(count);
    int avg = average(total, count);

    printf("总分 %d\n", total);
    printf("平均分 %d\n", avg);

    return 0;
}
