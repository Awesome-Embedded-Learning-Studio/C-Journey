#include <stdio.h>

int main(void) {
    int number = 1;

    while (number <= 5) {
        printf("number 是 %d\n", number);
        number = number + 1;
    }

    printf("循环结束，number 是 %d\n", number);
    return 0;
}
