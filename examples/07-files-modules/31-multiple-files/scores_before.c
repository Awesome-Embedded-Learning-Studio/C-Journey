#include <stdio.h>

int main(void) {
    int scores[] = {72, 95, 60, 88, 45, 79, 91, 63, 87, 50};
    int count = 10;

    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }

    int max = scores[0];
    for (int i = 1; i < count; i = i + 1) {
        if (scores[i] > max) {
            max = scores[i];
        }
    }

    double average = (double)sum / count;

    printf("人数：%d\n", count);
    printf("总分：%d\n", sum);
    printf("最高分：%d\n", max);
    printf("平均分：%.1f\n", average);
    return 0;
}
