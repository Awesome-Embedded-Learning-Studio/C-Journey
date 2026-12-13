#include <stdio.h>

int main(void) {
    int a = 1;
    int b = 1;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 1;
    b = 0;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 0;
    b = 1;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    a = 0;
    b = 0;
    printf("a=%d b=%d：!(a && b) 是 %d，!a || !b 是 %d\n", a, b, !(a && b), !a || !b);
    return 0;
}
