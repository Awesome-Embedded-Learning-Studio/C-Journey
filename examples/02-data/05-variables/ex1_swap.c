#include <stdio.h>

int main(void) {
    int a = 3;
    int b = 7;
    int t;
    printf("交换前：a 是 %d，b 是 %d\n", a, b);
    t = a;
    a = b;
    b = t;
    printf("交换后：a 是 %d，b 是 %d\n", a, b);
    return 0;
}
