#include <stdio.h>

int factorial(int n) {
    printf("进了 factorial(%d)。\n", n);
    if (n == 1) {
        printf("factorial(1) 交回 1。\n");
        return 1;
    }
    int result = n * factorial(n - 1);
    printf("factorial(%d) 交回 %d。\n", n, result);
    return result;
}

int main(void) {
    printf("4 的阶乘是 %d\n", factorial(4));
    return 0;
}
