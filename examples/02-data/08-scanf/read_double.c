#include <stdio.h>

int main(void) {
    double price = 0.0;

    printf("一件东西多少钱：\n");
    scanf("%lf", &price);
    printf("它的价格是 %.2f 元\n", price);
    return 0;
}
