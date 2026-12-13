#include <stdio.h>

int main(void) {
    int n;
    for (n = 1; n <= 5; n = n + 1) {
        if (n == 3) {
            continue;
        }
        printf("n 是 %d\n", n);
    }
    printf("循环后面，n 是 %d\n", n);
    return 0;
}
