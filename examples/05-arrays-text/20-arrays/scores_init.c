#include <stdio.h>

int main(void) {
    int scores[5] = {88, 92, 79, 95, 61};

    for (int i = 0; i < 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    return 0;
}
