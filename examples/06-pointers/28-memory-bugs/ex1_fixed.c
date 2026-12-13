#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int* scores = malloc(4 * sizeof(int));
    if (scores == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; i = i + 1) {
        scores[i] = i * 10;
    }
    for (int i = 0; i < 4; i = i + 1) {
        printf("%d ", scores[i]);
    }
    printf("合计 %d\n", scores[0] + scores[1] + scores[2] + scores[3]);
    free(scores);
    scores = NULL;
    return 0;
}
