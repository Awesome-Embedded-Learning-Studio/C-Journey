#include <stdio.h>

int main(void) {
    int count = 0;
    int sum = 0;
    int value = 0;

    printf("输入几个整数，最后输入 0 结束：\n");
    while (scanf("%d", &value) == 1) {
        if (value == 0) {
            break;
        }
        count = count + 1;
        sum = sum + value;
    }

    printf("你一共读了 %d 个数，加起来是 %d\n", count, sum);
    return 0;
}
