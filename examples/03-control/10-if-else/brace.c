#include <stdio.h>

int main(void) {
    int n = 0;

    printf("请输入一个整数：\n");
    scanf("%d", &n);

    if (n > 0) {
        printf("花括号第一行：n 是正数\n");
        printf("花括号第二行：这一行也跟着 if\n");
    }

    // clang-format off
    if (n > 0)
        printf("没花括号：只有这一行跟着 if\n");
    // clang-format on
    printf("没花括号：这一行总会打印\n");

    return 0;
}
