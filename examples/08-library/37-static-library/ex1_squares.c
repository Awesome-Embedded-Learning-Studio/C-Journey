#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* squares = list_new();
    if (squares == NULL) {
        printf("内存不够，列表没建起来。\n");
        return 1;
    }

    for (int i = 1; i <= 10; i++) {
        if (list_push(squares, i * i) == 0) {
            printf("第 %d 个数没放进去。\n", i);
            list_free(squares);
            return 1;
        }
    }

    for (int i = 0; i < list_size(squares); i++) {
        printf("%d 的平方是 %d\n", i + 1, list_get(squares, i));
    }

    list_free(squares);
    return 0;
}
