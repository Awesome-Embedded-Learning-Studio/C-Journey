/* 练习参考答案:油钱的错出在 liters 上,每百公里 8 升要除以 100.0 */
#include <stdio.h>

double fuel_cost(int km, double price) {
    double liters = km / 100.0 * 8.0;
    return liters * price;
}

int main(void) {
    printf("开 600 公里,油价每升 7.8 元,油钱 %.1f 元\n", fuel_cost(600, 7.8));
    return 0;
}
