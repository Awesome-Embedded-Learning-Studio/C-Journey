#include <stdio.h>

int main(void) {
    FILE* in = fopen("nope.txt", "r");
    if (in == NULL) {
        printf("nope.txt 打不开，名字和位置都要看一眼。\n");
        return 1;
    }

    fclose(in);
    return 0;
}
