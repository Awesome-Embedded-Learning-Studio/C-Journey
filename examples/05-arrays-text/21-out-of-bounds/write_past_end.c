#include <stdio.h>

int scores[5] = {92, 88, 90, 76, 85};
int total = 431;

int main(void) {
    for (int i = 0; i <= 5; i++) {
        scores[i] = 0;
    }

    printf("total 现在是 %d\n", total);

    return 0;
}
