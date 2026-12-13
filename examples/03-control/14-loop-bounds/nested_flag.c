#include <stdbool.h>
#include <stdio.h>

int main(void) {
    bool found = false;
    for (int a = 1; a <= 5; a = a + 1) {
        for (int b = 1; b <= 5; b = b + 1) {
            if (a * b > 10) {
                printf("%d 乘 %d 第一次超过 10\n", a, b);
                found = true;
                break;
            }
            printf("%d × %d = %d\n", a, b, a * b);
        }
        if (found) {
            break;
        }
    }
    printf("两层循环都停了。\n");
    return 0;
}
