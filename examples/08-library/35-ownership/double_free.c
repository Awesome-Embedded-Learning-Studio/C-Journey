#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    list_push(numbers, 42);

    list_free(numbers);
    list_free(numbers);

    printf("没走到这里。\n");

    return 0;
}
