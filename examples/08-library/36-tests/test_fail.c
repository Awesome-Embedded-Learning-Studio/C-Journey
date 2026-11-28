#include <stdio.h>

#include "list.h"

static int checks = 0;
static int failures = 0;

static void check_int(const char* what, int got, int expected) {
    checks++;
    if (got != expected) {
        printf("不对：%s，期望 %d，实际 %d\n", what, expected, got);
        failures++;
    }
}

int main(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        return 1;
    }

    list_push(numbers, 10);
    list_push(numbers, 20);
    list_push(numbers, 30);

    /* 这里我故意写错：放进去三个数，偏要它交回 2。 */
    check_int("三个数放完以后的大小", list_size(numbers), 2);

    list_free(numbers);

    if (failures == 0) {
        printf("%d 项检查都过了。\n", checks);
        return 0;
    }

    printf("%d 项检查里有 %d 项不对。\n", checks, failures);
    return 1;
}
