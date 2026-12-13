#include <stdio.h>

int main(void) {
    int numbers[10] = {0};
    int got = 0;
    for (int i = 0; i < 10; i = i + 1) {
        printf("请输入第 %d 个数：", i + 1);
        got = scanf("%d", &numbers[i]);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
    }
    for (int i = 9; i >= 0; i = i - 1) {
        printf("%d", numbers[i]);
        if (i > 0) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}
