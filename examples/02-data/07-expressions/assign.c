#include <stdio.h>

int main(void) {
    int price = 6;
    int count = 4;
    int total = price * count;

    printf("total = %d\n", total);

    total = total + price;
    printf("加一份以后 total = %d\n", total);

    return 0;
}
