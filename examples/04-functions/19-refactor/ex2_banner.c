/* 练习参考答案：印分隔线的活儿收进了 banner，main 只管排场怎么摆 */
#include <stdio.h>

void banner(void) {
    for (int i = 0; i < 20; i = i + 1) {
        printf("-");
    }
    printf("\n");
}

int main(void) {
    banner();
    printf("期中成绩\n");
    banner();
    return 0;
}
