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
    printf("read_score 读一个数：\n");
    printf("交回 %d，应该是 42\n", read_score());

    printf("sum_scores(3) 要三个数：\n");
    printf("交回 %d，应该是 92 + 88 + 90 = 270\n", sum_scores(3));

    printf("sum_scores(1) 读一个数：\n");
    printf("交回 %d，应该是 42\n", sum_scores(1));

    printf("average(270, 3) 交回 %d，应该是 90\n", average(270, 3));

    printf("average(90, 1) 交回 %d，应该是 90\n", average(90, 1));

    return 0;
}
