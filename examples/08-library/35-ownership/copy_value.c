#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();

    int mine = 7;
    list_push(numbers, mine);
    mine = 99;

    printf("我这边 mine 现在是 %d\n", mine);
    printf("列表里第 0 个还是 %d\n", list_get(numbers, 0));

    list_free(numbers);

    return 0;
}
