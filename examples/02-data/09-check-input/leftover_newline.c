#include <stdio.h>

int main(void) {
    int number = 0;
    int count = 0;
    char next = '?';

    printf("请输入一个整数：\n");
    count = scanf("%d", &number);
    printf("number 的值：%d，返回值：%d\n", number, count);

    count = scanf("%c", &next);
    printf("next 的字符编码：%d，返回值：%d\n", next, count);
    printf("next 的样子：[%c]\n", next);
    return 0;
}
