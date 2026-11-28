#include <stdio.h>

void print_rule(int n) {
    for (int i = 0; i < n; i++) {
        printf("-");
    }
    printf("\n");
}

int main(void) {
    printf("成绩单\n");

    print_rule(10);
    printf("语文 92\n");

    print_rule(6);
    printf("数学 88\n");

    print_rule(4);
    printf("英语 95\n");

    return 0;
}
