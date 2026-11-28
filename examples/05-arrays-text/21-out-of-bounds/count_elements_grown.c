#include <stdio.h>

int main(void) {
    int scores[] = {92, 88, 90, 76, 85, 99};
    int count = sizeof(scores) / sizeof(scores[0]);

    for (int i = 0; i < count; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    printf("一共有 %d 个元素\n", count);

    return 0;
}
