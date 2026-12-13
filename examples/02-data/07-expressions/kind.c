#include <stdio.h>

int main(void) {
    int total = 248;
    int count = 3;
    double stored = total / count;
    double exact = (double)total / count;
    printf("total / count 存进 double 的是 %.2f\n", stored);
    printf("(double)total / count 是 %.2f\n", exact);
    return 0;
}
