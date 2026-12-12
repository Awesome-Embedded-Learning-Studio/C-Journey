#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int* p = scores;

    for (int i = 0; i < 5; i = i + 1) {
        printf("scores[%d] 是 %d，*(p + %d) 也是 %d\n", i, scores[i], i, *(p + i));
    }
    return 0;
}
