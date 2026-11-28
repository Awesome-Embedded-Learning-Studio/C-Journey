#include <stdio.h>

int main(void) {
    int score1 = 88;
    int score2 = 92;
    int score3 = 79;
    int score4 = 95;
    int score5 = 61;

    int total = score1 + score2 + score3 + score4 + score5;
    double average = total / 5.0;

    printf("总分 %d\n", total);
    printf("平均分 %.2f\n", average);

    return 0;
}
