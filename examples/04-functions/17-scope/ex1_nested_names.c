/* 全局、函数、函数里的块，三处同名的 level 各管各的范围 */
#include <stdio.h>

int level = 1;

void show(void) {
    int level = 2;
    printf("show 里头，level 是 %d\n", level);
    if (level == 2) {
        int level = 3;
        printf("最里头的块里，level 是 %d\n", level);
    }
    printf("show 的块收了，level 是 %d\n", level);
}

int main(void) {
    printf("main 里头，level 是 %d\n", level);
    show();
    printf("show 回去了，level 是 %d\n", level);
    return 0;
}
