#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("内存不够，列表没建起来。\n");
        return 1;
    }

    for (int i = 1; i <= 6; i++) {
        if (list_push(numbers, i * i) == 0) {
            printf("第 %d 个数没放进去。\n", i);
            list_free(numbers);
            return 1;
        }
    }

    printf("列表里现在有 %d 个数\n", list_size(numbers));
    for (int i = 0; i < list_size(numbers); i++) {
        printf("第 %d 个是 %d\n", i, list_get(numbers, i));
    }

    printf("下标 99 读出来是 %d\n", list_get(numbers, 99));

    list_free(numbers);
    return 0;
}
