#include <stdio.h>

int main(void) {
    int number = 1;

    while (number <= 5) {
        printf("number 是 %d\n", number);
        number = number + 1;
    }

    return 0;
}
