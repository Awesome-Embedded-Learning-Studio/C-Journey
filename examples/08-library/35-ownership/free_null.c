#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* empty = NULL;

    list_free(empty);
    printf("还了一个空指针，程序没有停下来。\n");

    struct list* numbers = list_new();
    printf("真有列表的时候，能读出 %d 个数\n", list_size(numbers));
    list_free(numbers);

    return 0;
}
