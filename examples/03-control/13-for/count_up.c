#include <stdio.h>

int main(void) {
    int number;
    for (number = 1; number <= 5; number = number + 1) {
        printf("number 是 %d\n", number);
    }
    printf("循环收场，number 是 %d\n", number);
    return 0;
}
