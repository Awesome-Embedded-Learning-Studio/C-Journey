#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int sum = 0;
    for (int i = 0; i < 5; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("总和是 %d\n", sum);
    return 0;
}
