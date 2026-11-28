#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    list_push(numbers, 42);
    list_push(numbers, 7);

    printf("列表里有 %d 个数\n", list_size(numbers));

    return 0;
}
