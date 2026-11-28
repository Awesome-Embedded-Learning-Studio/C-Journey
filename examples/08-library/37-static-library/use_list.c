#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* squares = list_new();
    if (squares == NULL) {
        printf("列表没建起来。\n");
        return 1;
    }

    for (int i = 1; i <= 5; i++) {
        if (list_push(squares, i * i) == 0) {
            printf("第 %d 个数没能放进去。\n", i);
            list_free(squares);
            return 1;
        }
    }

    printf("列表里现在有 %d 个数：", list_size(squares));
    for (int i = 0; i < list_size(squares); i++) {
        printf("%d", list_get(squares, i));
        if (i < list_size(squares) - 1) {
            printf(" ");
        }
    }
    printf("\n");

    list_free(squares);
    return 0;
}
