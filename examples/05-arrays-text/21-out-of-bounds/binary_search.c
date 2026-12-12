#include <stdio.h>

int find(int scores[], int length, int target) {
    int low = 0;
    int high = length - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (scores[mid] == target) {
            return mid;
        }
        if (scores[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main(void) {
    int scores[10] = {60, 64, 72, 73, 78, 85, 88, 90, 91, 95};
    int target = 0;
    int got = 0;
    printf("要找的成绩：");
    got = scanf("%d", &target);
    if (got != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    int at = find(scores, sizeof(scores) / sizeof(scores[0]), target);
    if (at == -1) {
        printf("%d 不在表里\n", target);
    } else {
        printf("%d 在表里，下标是 %d\n", target, at);
    }
    return 0;
}
