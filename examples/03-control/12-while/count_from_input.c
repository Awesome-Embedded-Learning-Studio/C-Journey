#include <stdio.h>

int main(void) {
    int limit = 0;
    int count = 0;

    printf("要数到几：\n");
    if (scanf("%d", &limit) != 1) {
        printf("没读到数字，我停下来\n");
        return 1;
    }

    while (count < limit) {
        count = count + 1;
        printf("第 %d 次\n", count);
    }

    printf("一共数了 %d 次\n", count);
    return 0;
}
