#include <stdio.h>

int main(void) {
    int n = 0;

    printf("请输入一个整数：\n");
    scanf("%d", &n);

    printf("n > 0 的结果：%d\n", n > 0);

    if (n > 0) {
        printf("你输入的是正数\n");
    }

    return 0;
}
