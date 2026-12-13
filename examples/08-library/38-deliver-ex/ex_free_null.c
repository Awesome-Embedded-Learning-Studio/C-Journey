#include <stdio.h>

#include "list.h"

int main(void) {
    list_free(NULL);
    printf("list_free(NULL) 以后程序还在跑。\n");
    return 0;
}
