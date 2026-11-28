#include <stdio.h>

int main(void) {
    int scores[5];
    int total = 0;

    printf("请输入 5 个分数，用空格隔开：\n");
    for (int i = 0; i < 5; i++) {
        scanf("%d", &scores[i]);
    }

    for (int i = 0; i < 5; i++) {
        printf("第 %d 个分数是 %d\n", i + 1, scores[i]);
    }

    for (int i = 0; i < 5; i++) {
        total += scores[i];
    }

    double average = total / 5.0;
    printf("总分 %d，平均分 %.2f\n", total, average);

    return 0;
}
