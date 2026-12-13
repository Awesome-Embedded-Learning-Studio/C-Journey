#include <stdio.h>

int main(void) {
    int scores[6] = {78, 92, 85, 66, 41, 90};
    int count = sizeof(scores) / sizeof(scores[0]);
    int sum = 0;

    for (int* p = scores; p != scores + count; p = p + 1) {
        sum = sum + *p;
    }
    printf("总和是 %d\n", sum);
    return 0;
}
