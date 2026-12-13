/* 练习参考答案：三处同名的 level，里层的把外层的遮住，出来了又露回去 */
#include <stdio.h>

int level = 1;

void show(void) {
    int level = 2;
    printf("进了 show，level 是 %d\n", level);
    if (level == 2) {
        int level = 3;
        printf("show 里最深的那块，level 是 %d\n", level);
    }
    printf("深的那块收了，show 里 level 是 %d\n", level);
}

int main(void) {
    printf("main 里，level 是 %d\n", level);
    show();
    printf("show 回去了，main 里 level 是 %d\n", level);
    return 0;
}
