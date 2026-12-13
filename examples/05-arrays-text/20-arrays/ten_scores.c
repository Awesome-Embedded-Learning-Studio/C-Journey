#include <stdio.h>

int main(void) {
    int scores[10] = {90, 85, 72};
    printf("格子 0 里是 %d\n", scores[0]);
    printf("格子 2 里是 %d\n", scores[2]);
    printf("只装了三个数，格子 3 里是 %d\n", scores[3]);
    printf("格子 9 里是 %d\n", scores[9]);
    return 0;
}
