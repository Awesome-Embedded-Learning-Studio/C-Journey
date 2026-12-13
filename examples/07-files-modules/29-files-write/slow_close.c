#include <stdio.h>
#include <unistd.h>

int main(void) {
    FILE* f = fopen("demo.txt", "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "Li Lei 78\n");
    fprintf(f, "Wang Fang 92\n");
    fprintf(f, "Chen Lin 85\n");
    printf("三行已经交给了 fprintf，文件要等 fclose 才关\n");

    sleep(8);

    fclose(f);
    printf("fclose 走完了，字落到 demo.txt 里了\n");
    return 0;
}
