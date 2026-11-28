#include <stdio.h>

int main(void) {
    int count = 0;

    while (1) {
        count = count + 1;
        printf("转了 %d 圈，还没停\n", count);
    }

    return 0;
}
