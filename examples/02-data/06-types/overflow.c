#include <stdio.h>

int main(void) {
    int big = 2147483647;

    printf("现在装的是 %d\n", big);
    big = big + 1;
    printf("再加一，装的是 %d\n", big);
    return 0;
}
