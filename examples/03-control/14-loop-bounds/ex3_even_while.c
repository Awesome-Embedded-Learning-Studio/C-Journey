#include <stdio.h>

int main(void) {
    int limit = 0;
    int number = 2;
    int got = 0;
    printf("请输入上限：");
    got = scanf("%d", &limit);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    while (number <= limit) {
        printf("%d\n", number);
        number = number + 2;
    }
    printf("循环收场，number 是 %d\n", number);
    return 0;
}
