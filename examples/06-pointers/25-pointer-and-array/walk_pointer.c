#include <stdio.h>

int main(void) {
    int scores[5] = {78, 92, 85, 66, 41};
    int count = sizeof(scores) / sizeof(scores[0]);

    for (int* p = scores; p != scores + count; p = p + 1) {
        printf("%d\n", *p);
    }
    return 0;
}
