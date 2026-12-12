#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int score = 0;
    printf("请输入一个成绩：");
    if (scanf("%d", &score) != 1) {
        printf("没读到要的数，程序停下。\n");
        return 1;
    }
    bool is_pass = score >= 60;
    printf("is_pass 里装的是 %d\n", is_pass);
    if (is_pass) {
        printf("%d 分，及格。\n", score);
    } else {
        printf("%d 分，不及格。\n", score);
    }
    return 0;
}
