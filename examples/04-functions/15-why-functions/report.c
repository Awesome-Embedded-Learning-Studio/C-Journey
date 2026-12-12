/* 成绩单程序：重复的段落收进了 print_divider 和 print_header */
#include <stdio.h>

/* 画一条 width 个字符宽的分隔线，长度由调用的人递进来 */
void print_divider(int width) {
    for (int i = 0; i < width; i = i + 1) {
        printf("-");
    }
    printf("\n");
}

void print_header(void) {
    printf("姓名        成绩\n");
}

int main(void) {
    printf("期中成绩\n");
    print_divider(40);
    print_header();
    printf("张晓航      92\n");
    printf("李心怡      87\n");
    printf("王大山      78\n");
    print_divider(40);
    printf("期末成绩\n");
    print_divider(40);
    print_header();
    printf("张晓航      95\n");
    printf("李心怡      90\n");
    printf("王大山      84\n");
    print_divider(40);
    return 0;
}
