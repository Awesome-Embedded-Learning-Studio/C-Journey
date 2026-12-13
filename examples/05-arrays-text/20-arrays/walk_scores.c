#include <stdio.h>

int main(void) {
    int scores[10] = {90, 85, 72, 64, 91, 78, 88, 73, 95, 60};
    int length = sizeof(scores) / sizeof(scores[0]);
    for (int i = 0; i < length; i = i + 1) {
        printf("格子 %d 里是 %d\n", i, scores[i]);
    }
    printf("一共有 %d 个成绩\n", length);
    return 0;
}
