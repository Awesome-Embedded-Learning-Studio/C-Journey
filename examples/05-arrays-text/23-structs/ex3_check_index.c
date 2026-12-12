#include <stdio.h>

int main(void) {
    int scores[5] = {72, 85, 60, 91, 78};
    int i = 0;
    int got = 0;
    printf("要看几号格子（0 到 4）：");
    got = scanf("%d", &i);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    if (i >= 0 && i < 5) {
        printf("scores[%d] 是 %d\n", i, scores[i]);
    } else {
        printf("%d 出了 0 到 4 的范围，不取。\n", i);
    }
    return 0;
}
