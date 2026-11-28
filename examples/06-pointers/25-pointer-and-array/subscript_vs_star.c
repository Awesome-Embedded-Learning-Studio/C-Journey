#include <stdio.h>

int main(void) {
    int a[5] = {10, 20, 30, 40, 50};
    int* p = a;

    printf("a[2] 是 %d\n", a[2]);
    printf("p[2] 是 %d\n", p[2]);
    printf("*(p + 2) 是 %d\n", *(p + 2));

    return 0;
}
