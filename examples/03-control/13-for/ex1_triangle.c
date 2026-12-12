#include <stdio.h>

int main(void) {
    int rows = 0;
    int got = 0;
    printf("要几行？");
    got = scanf("%d", &rows);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    for (int row = 1; row <= rows; row = row + 1) {
        for (int star = 1; star <= row; star = star + 1) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
