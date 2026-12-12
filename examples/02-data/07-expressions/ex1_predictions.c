#include <stdio.h>

int main(void) {
    int n = 5;
    int m = 3;
    int k = m++;
    n += n * 2;
    printf("7 + 3 * 4 %% 5 - 2 = %d\n", 7 + 3 * 4 % 5 - 2);
    printf("20 / 4 * 2 = %d\n", 20 / 4 * 2);
    printf("10 %% 3 + 1.5 = %.1f\n", 10 % 3 + 1.5);
    printf("n += n * 2 以后，n 是 %d\n", n);
    printf("m++ 交给 k 的是 %d，m 变成 %d\n", k, m);
    return 0;
}
