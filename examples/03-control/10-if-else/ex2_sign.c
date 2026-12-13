#include <stdio.h>

int main(void) {
    int n = 0;
    printf("请输入一个整数：");
    if (scanf("%d", &n) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (n > 0) {
        printf("%d 是正数。\n", n);
    } else if (n < 0) {
        printf("%d 是负数。\n", n);
    } else {
        printf("0 不算正数也不算负数。\n");
    }
    return 0;
}
