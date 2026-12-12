#include <stdio.h>

int divide(int total, int per, int* remainder) {
    *remainder = total % per;
    return total / per;
}

int main(void) {
    int quotient = 0;
    int remainder = 0;

    quotient = divide(17, 5, &remainder);
    printf("17 除以 5，商是 %d，余数是 %d\n", quotient, remainder);
    return 0;
}
