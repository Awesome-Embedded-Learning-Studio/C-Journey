#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};
    int* p = a;

    printf("sizeof(a) 是 %zu\n", sizeof(a));
    printf("sizeof(p) 是 %zu\n", sizeof(p));

    return 0;
}
