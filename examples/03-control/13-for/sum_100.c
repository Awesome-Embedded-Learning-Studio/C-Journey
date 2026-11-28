#include <stdio.h>

int main(void) {
    int sum = 0;

    for (int number = 1; number <= 100; number++) {
        sum = sum + number;
    }

    printf("1 加到 100 的和：%d\n", sum);
    return 0;
}
