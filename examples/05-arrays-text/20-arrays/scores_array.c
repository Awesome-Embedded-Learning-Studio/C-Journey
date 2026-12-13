#include <stdio.h>

int main(void) {
    int scores[10] = {0};
    int count = 0;
    int score = 0;
    int got = 0;
    printf("请输入成绩（0 到 100，输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (score < 0 || score > 100) {
            printf("成绩要在 0 到 100 之间，这一个数不算。\n");
            continue;
        }
        if (count == 10) {
            printf("数组只有 10 个格子，装不下了，程序停下。\n");
            return 1;
        }
        scores[count] = score;
        count = count + 1;
    }
    printf("收进的成绩：\n");
    for (int i = 0; i < count; i = i + 1) {
        printf("%d ", scores[i]);
    }
    printf("\n");
    int sum = 0;
    int max = 0;
    double average = 0.0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
        if (scores[i] > max) {
            max = scores[i];
        }
    }
    if (count > 0) {
        average = sum * 1.0 / count;
    }
    printf("收到 %d 个成绩，平均分 %.1f，最高分 %d\n", count, average, max);
    return 0;
}
