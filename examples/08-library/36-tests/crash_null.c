#include <stdio.h>

#include "list.h"

int main(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        return 1;
    }

    list_push(numbers, 1);
    list_push(numbers, 2);
    list_free(numbers);
    numbers = NULL;

    /* list.h 里写了 l 不能是 NULL，这一行会崩，程序就此收场。 */
    list_push(numbers, 3);

    return 0;
}
