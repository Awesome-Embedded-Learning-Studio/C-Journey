#include <stdio.h>

int read_score(void) {
    int score = 0;
    scanf("%d", &score);
    return score;
}

int sum_scores(int count) {
    int total = 0;
    for (int i = 0; i < count - 1; i++) {
        int score = read_score();
        total += score;
        printf("第 %d 轮读到 %d，total 现在是 %d\n", i + 1, score, total);
    }
    return total;
}

int average(int total, int count) {
    return total / count;
}

int main(void) {
    printf("sum_scores(3) 要三个数：\n");
    printf("交回 %d，应该是 270\n", sum_scores(3));

    return 0;
}
