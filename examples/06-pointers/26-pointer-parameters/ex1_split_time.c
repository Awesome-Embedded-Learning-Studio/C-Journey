#include <stdio.h>

void split_time(int minutes, int* hours, int* rest) {
    *hours = minutes / 60;
    *rest = minutes % 60;
}

int main(void) {
    int hours = 0;
    int rest = 0;

    split_time(135, &hours, &rest);
    printf("135 分钟是 %d 小时 %d 分钟\n", hours, rest);
    return 0;
}
