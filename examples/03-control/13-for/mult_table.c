#include <stdio.h>

int main(void) {
    for (int col = 1; col <= 9; col = col + 1) {
        printf("%4d", col);
    }
    printf("\n");
    for (int row = 1; row <= 9; row = row + 1) {
        for (int col = 1; col <= 9; col = col + 1) {
            printf("%4d", row * col);
        }
        printf("\n");
    }
    return 0;
}
