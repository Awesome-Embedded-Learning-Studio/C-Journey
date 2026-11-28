#include <stdio.h>

int main(void) {
    int sum = 0;
    int number = 1;

    while (number <= 5) {
        sum = sum + number;
        number = number + 1;
    }

    printf("1 加到 5 是 %d\n", sum);
    return 0;
}
