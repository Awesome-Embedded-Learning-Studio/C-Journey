#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 4;
    int count = 0;
    int score = 0;
    int got = 0;
    int* data = NULL;
    data = malloc(sizeof(int) * capacity);
    if (data == NULL) {
        printf("内存没申请到，程序停下。\n");
        return 1;
    }
    printf("请输入整数（输入 -1 结束）：");
    while (1) {
        got = scanf("%d", &score);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            free(data);
            return 1;
        }
        if (score == -1) {
            break;
        }
        if (count == capacity) {
            int* bigger = realloc(data, sizeof(int) * capacity * 2);
            if (bigger == NULL) {
                printf("扩容没有成功，程序停下。\n");
                free(data);
                return 1;
            }
            data = bigger;
            capacity = capacity * 2;
        }
        data[count] = score;
        count = count + 1;
    }
    for (int i = 0; i < count; i = i + 1) {
        printf("%d ", data[i]);
    }
    printf("\n");
    printf("一共收了 %d 个，容量是 %d\n", count, capacity);
    free(data);
    data = NULL;
    return 0;
}
