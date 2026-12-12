#include <stdio.h>

int main(void) {
    int count = 0;
    double price = 0.0;
    int got = 0;
    printf("请输入数量和单价：");
    got = scanf("%d %lf", &count, &price);
    if (got != 2) {
        printf("数量和单价没读全，程序停下。\n");
        return 1;
    }
    printf("总价是 %.2f\n", count * price);
    return 0;
}
