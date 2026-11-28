#include <stdio.h>

int main(void) {
    int count = 0;

    while (count < 5) {
        count = count + 1;
        printf("第 %d 次\n", count);
    }

    printf("循环停了，count 是 %d\n", count);
    return 0;
}
