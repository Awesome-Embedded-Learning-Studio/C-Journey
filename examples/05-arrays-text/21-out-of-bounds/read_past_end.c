#include <stdio.h>

int main(void) {
    int scores[5] = {92, 88, 90, 76, 85};

    for (int i = 0; i <= 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    return 0;
}
