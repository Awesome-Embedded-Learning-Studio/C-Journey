#include <stdio.h>

int main(void) {
    int n = 0;
    int count = 0;
    int doubled = 0;

    printf("请输入一个整数：\n");
    count = scanf("%d", &n);

    if (count > 0) {
        doubled = n * 2;
        printf("返回值是 %d，n 的两倍是 %d\n", count, doubled);
    } else {
        printf("返回值是 %d，输入不能用。\n", count);
    }

    return 0;
}
