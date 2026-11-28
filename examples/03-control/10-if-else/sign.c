#include <stdio.h>

int main(void) {
    int n = 0;

    printf("请输入一个整数：\n");
    scanf("%d", &n);

    if (n > 0) {
        printf("正数\n");
    } else {
        printf("不是正数\n");
    }

    return 0;
}
