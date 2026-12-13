#include <stdio.h>

void min_max(int scores[], int length, int* max, int* min) {
    *max = scores[0];
    *min = scores[0];
    for (int i = 1; i < length; i = i + 1) {
        if (scores[i] > *max) {
            *max = scores[i];
        }
        if (scores[i] < *min) {
            *min = scores[i];
        }
    }
}

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int max = 0;
    int min = 0;

    min_max(scores, 5, &max, &min);
    printf("最大 %d，最小 %d\n", max, min);
    return 0;
}
