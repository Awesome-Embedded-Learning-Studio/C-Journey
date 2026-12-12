#include <stdio.h>

int main(void) {
    int a = 0;
    int b = 0;
    int got = 0;
    printf("请输入两个整数：");
    got = scanf("%d %d", &a, &b);
    printf("读到了 %d 个\n", got);
    printf("a 是 %d，b 是 %d\n", a, b);
    return 0;
}
