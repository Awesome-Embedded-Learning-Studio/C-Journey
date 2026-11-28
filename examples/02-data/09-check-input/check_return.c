#include <stdio.h>

int main(void) {
    int number = 42;
    int count = 0;

    printf("请输入一个整数：\n");
    count = scanf("%d", &number);
    printf("scanf 的返回值：%d\n", count);
    printf("number 的值：%d\n", number);
    return 0;
}
