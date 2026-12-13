#include <stdio.h>

int main(void) {
    int score = 0;
    int got = 0;
    while (got != 1) {
        printf("请输入一个成绩：");
        got = scanf("%d", &score);
        if (got == EOF) {
            printf("没读到要的数，程序停下。\n");
            return 1;
        }
        if (got == 0) {
            printf("没认出数来，请重新输一遍。\n");
            int ch = getchar();
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
        }
    }
    printf("读到了 %d\n", score);
    return 0;
}
