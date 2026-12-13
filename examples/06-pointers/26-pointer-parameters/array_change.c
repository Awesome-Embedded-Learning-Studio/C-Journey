#include <stdio.h>

void add_five(int scores[], int length) {
    for (int i = 0; i < length; i = i + 1) {
        scores[i] = scores[i] + 5;
    }
}

int main(void) {
    int scores[4] = {10, 20, 30, 40};

    add_five(scores, 4);
    printf("%d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    return 0;
}
