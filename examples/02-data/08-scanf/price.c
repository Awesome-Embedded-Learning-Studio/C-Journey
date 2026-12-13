#include <stdio.h>

int main(void) {
    double price = 0.0;
    printf("请输入一件商品的价钱：");
    scanf("%lf", &price);
    printf("价钱是 %.2f\n", price);
    return 0;
}
