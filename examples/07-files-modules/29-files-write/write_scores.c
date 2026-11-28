#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "w");

    fprintf(fp, "%s %d\n", "张三", 92);
    fprintf(fp, "%s %d\n", "李四", 88);
    fprintf(fp, "%s %d\n", "王五", 90);

    fclose(fp);

    printf("三个人的分数写进 scores.txt\n");

    return 0;
}
