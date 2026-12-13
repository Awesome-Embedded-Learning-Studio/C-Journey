#include <stdio.h>

int main(void) {
    int a = 2;
    int b = 40;
    int c = a + b;
    printf("c 是 %d\n", c);
    a = 100;
    printf("a 改成 %d 了，c 还是 %d\n", a, c);
    return 0;
}
