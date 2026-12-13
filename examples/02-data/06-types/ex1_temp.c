#include <stdio.h>

int main(void) {
    double f = 68.0;
    double c = 5.0 / 9.0 * (f - 32);
    printf("华氏 %.1f 度是摄氏 %.1f 度\n", f, c);
    return 0;
}
