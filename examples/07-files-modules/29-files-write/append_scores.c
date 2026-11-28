#include <stdio.h>

int main(void) {
    FILE* fp = fopen("scores.txt", "a");

    fprintf(fp, "%s %d\n", "赵六", 76);
    fprintf(fp, "%s %d\n", "孙七", 85);
    fprintf(fp, "%s %d\n", "周八", 95);

    fclose(fp);

    printf("又追加了三个人的分数\n");

    return 0;
}
