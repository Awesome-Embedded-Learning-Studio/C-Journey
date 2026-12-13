#include <stdio.h>

int main(void) {
    int sum = 0;
    for (int number = 1; number <= 5; number = number + 1) {
        sum = sum + number;
    }
    printf("1 加到 5 的和是 %d\n", sum);
    return 0;
}
