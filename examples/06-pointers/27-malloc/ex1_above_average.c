#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    int sum = 0;
    double average = 0.0;
    int* scores = NULL;
    printf("要读几个分数？");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n <= 0) {
        printf("个数得是正数，程序停下。\n");
        return 1;
    }
    scores = malloc(sizeof(int) * n);
    if (scores == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    for (int i = 0; i < n; i = i + 1) {
        if (scanf("%d", &scores[i]) != 1) {
            printf("没读到要的数，程序停下。\n");
            free(scores);
            return 1;
        }
    }
    for (int i = 0; i < n; i = i + 1) {
        sum = sum + scores[i];
    }
    average = sum * 1.0 / n;
    printf("平均分 %.1f，高于平均分的有：\n", average);
    for (int i = 0; i < n; i = i + 1) {
        if (scores[i] > average) {
            printf("%d\n", scores[i]);
        }
    }
    free(scores);
    scores = NULL;
    return 0;
}
