#include <stdio.h>

int main(void) {
    int a[5] = {10, 20, 30, 40, 50};
    int* p = a;
    int total = 0;

    for (int i = 0; i < 5; i++) {
        total += *p;
        p++;
    }

    printf("总和是 %d\n", total);

    return 0;
}
