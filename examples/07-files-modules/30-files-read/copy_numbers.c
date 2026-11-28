#include <stdio.h>

int main(void) {
    FILE* in = fopen("numbers.txt", "r");

    if (in == NULL) {
        printf("打不开 numbers.txt\n");
        return 1;
    }

    FILE* out = fopen("copy.txt", "w");

    if (out == NULL) {
        printf("打不开 copy.txt，输入文件也得关上\n");
        fclose(in);
        return 1;
    }

    int x = 0;

    while (fscanf(in, "%d", &x) == 1) {
        fprintf(out, "%d\n", x);
    }

    if (ferror(in)) {
        printf("读 numbers.txt 的时候出错了，两个文件都关上\n");
        fclose(out);
        fclose(in);
        return 1;
    }

    int n = fscanf(in, "%d", &x);

    if (n != EOF) {
        printf("numbers.txt 里有一行不是数字，复制停在那里\n");
        fclose(out);
        fclose(in);
        return 1;
    }

    fclose(out);
    fclose(in);

    printf("numbers.txt 复制到了 copy.txt\n");

    return 0;
}
