#include <stdio.h>

int main(void) {
    int i = 5;
    int a = i++;
    printf("i++ 交出的是 %d，i 变成 %d\n", a, i);
    int j = 5;
    int b = ++j;
    printf("++j 交出的是 %d，j 变成 %d\n", b, j);
    return 0;
}
