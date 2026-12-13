#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int count = sizeof(scores) / sizeof(scores[0]);
    int sum = 0;
    for (int i = 0; i < count; i = i + 1) {
        sum = sum + scores[i];
    }
    printf("平均分：%.1f\n", (double)sum / count);
    return 0;
}
