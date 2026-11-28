#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;

    printf("这个班有几个学生？\n");
    scanf("%d", &n);

    printf("每个 int 占 %zu 个字节，%d 个一共要 %zu 个字节\n", sizeof(int), n, n * sizeof(int));

    int* scores = malloc(n * sizeof(int));
    if (scores == NULL) {
        printf("内存没申请下来，程序到此为止。\n");
        return 1;
    }

    printf("输入 %d 个分数：\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &scores[i]);
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        printf("第 %d 个分数是 %d\n", i + 1, scores[i]);
        total += scores[i];
    }

    printf("总分 %d\n", total);

    free(scores);
    scores = NULL;

    return 0;
}
