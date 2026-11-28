#include <stdio.h>

void split_time(int total, int* hours, int* minutes, int* seconds) {
    *hours = total / 3600;
    *minutes = (total % 3600) / 60;
    *seconds = total % 60;
}

int main(void) {
    int total = 3723;
    int h = 0;
    int m = 0;
    int s = 0;

    split_time(total, &h, &m, &s);
    printf("%d 秒是 %d 小时 %d 分 %d 秒\n", total, h, m, s);

    return 0;
}
