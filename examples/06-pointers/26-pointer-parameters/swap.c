#include <stdio.h>

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int main(void) {
    int x = 3;
    int y = 8;

    printf("换之前 x 是 %d，y 是 %d\n", x, y);
    swap(&x, &y);
    printf("换之后 x 是 %d，y 是 %d\n", x, y);
    return 0;
}
