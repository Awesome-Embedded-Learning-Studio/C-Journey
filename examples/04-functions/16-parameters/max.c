#include <stdio.h>

int max(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int main(void) {
    printf("3 和 7 里大的那个是 %d\n", max(3, 7));
    printf("12 和 5 里大的那个是 %d\n", max(12, 5));

    return 0;
}
