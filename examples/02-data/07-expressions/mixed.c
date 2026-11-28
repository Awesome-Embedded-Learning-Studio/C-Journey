#include <stdio.h>

int main(void) {
    int count = 3;
    double price = 2.5;
    double total = count * price;

    printf("%d 个，每个 %.1f 元，一共 %.1f 元\n", count, price, total);
    printf("7 / 2 = %d\n", 7 / 2);
    printf("7 / 2.0 = %.1f\n", 7 / 2.0);

    return 0;
}
