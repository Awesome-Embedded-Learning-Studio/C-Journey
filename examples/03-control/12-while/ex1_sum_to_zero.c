#include <stdio.h>

int main(void) {
    int sum = 0;
    int n = 0;
    int got = 0;
    printf("请输入整数，0 表示结束：");
    while (1) {
        got = scanf("%d", &n);
        if (got != 1) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (n == 0) {
            break;
        }
        sum = sum + n;
    }
    printf("总和是 %d\n", sum);
    return 0;
}
