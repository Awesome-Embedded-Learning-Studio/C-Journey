#include <stdio.h>

#define MAX_SCORES 100

int main(void) {
    int scores[MAX_SCORES];
    int n = 0;

    printf("这个班有几个学生？\n");
    scanf("%d", &n);

    if (n > MAX_SCORES) {
        printf("最多只能放 %d 个，多了装不下。\n", MAX_SCORES);
        return 1;
    }

    printf("输入 %d 个分数：\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &scores[i]);
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        total += scores[i];
    }

    printf("总分 %d\n", total);

    return 0;
}
