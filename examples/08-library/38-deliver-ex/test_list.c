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

static void test_three_numbers(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("空表的大小", list_size(numbers), 0);

    check_int("放下第 1 个数", list_push(numbers, 10), 1);
    check_int("放下第 2 个数", list_push(numbers, 20), 1);
    check_int("放下第 3 个数", list_push(numbers, 30), 1);

    check_int("三个数放完以后的大小", list_size(numbers), 3);
    check_int("读第 0 个", list_get(numbers, 0), 10);
    check_int("读第 1 个", list_get(numbers, 1), 20);
    check_int("读第 2 个", list_get(numbers, 2), 30);

    list_free(numbers);
}

static void test_edges(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("空表读第 0 个", list_get(numbers, 0), 0);
    check_int("空表读第 -1 个", list_get(numbers, -1), 0);

    /* list.c 开始时把容量定成 4，这里放满 4 个，再放第 5 个。 */
    check_int("放下第 1 个数", list_push(numbers, 1), 1);
    check_int("放下第 2 个数", list_push(numbers, 2), 1);
    check_int("放下第 3 个数", list_push(numbers, 3), 1);
    check_int("放下第 4 个数", list_push(numbers, 4), 1);
    check_int("容量放满以后的大小", list_size(numbers), 4);

    check_int("第 5 个数还放得进去", list_push(numbers, 5), 1);
    check_int("第 5 个数进去以后的大小", list_size(numbers), 5);
    check_int("换过地方以后，第 0 个还在", list_get(numbers, 0), 1);
    check_int("换过地方以后，第 4 个是新的", list_get(numbers, 4), 5);

    check_int("越界读第 5 个", list_get(numbers, 5), 0);
    check_int("越界读第 -1 个", list_get(numbers, -1), 0);

    list_free(numbers);
}

static void test_insert(void) {
    struct list* numbers = list_new();
    if (numbers == NULL) {
        printf("列表没建起来。\n");
        failures++;
        return;
    }

    check_int("插进空表的下标 0", list_insert(numbers, 0, 20), 1);
    check_int("再往头上插一个 10", list_insert(numbers, 0, 10), 1);
    check_int("插到中间的下标 1，值 15", list_insert(numbers, 1, 15), 1);
    check_int("插完以后第 1 个是 15", list_get(numbers, 1), 15);
    check_int("让位的 20 挪到了下标 2", list_get(numbers, 2), 20);
    check_int("下标等于大小，插到末尾", list_insert(numbers, 3, 30), 1);
    check_int("越界插入下标 9 交回 0", list_insert(numbers, 9, 50), 0);
    check_int("越界以后大小没变", list_size(numbers), 4);

    list_free(numbers);
}

int main(void) {
    test_three_numbers();
    test_edges();
    test_insert();

    if (failures == 0) {
        printf("%d 项检查都过了。\n", checks);
        return 0;
    }

    printf("%d 项检查里有 %d 项不对。\n", checks, failures);
    return 1;
}
