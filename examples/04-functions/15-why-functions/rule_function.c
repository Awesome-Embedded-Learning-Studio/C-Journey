#include <stdio.h>

void print_rule(void) {
    for (int i = 0; i < 20; i++) {
        printf("-");
    }
    printf("\n");
}

int main(void) {
    printf("成绩单\n");

    print_rule();
    printf("语文 92\n");

    print_rule();
    printf("数学 88\n");

    print_rule();
    printf("英语 95\n");

    return 0;
}
