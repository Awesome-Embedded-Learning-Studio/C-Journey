#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* cell;
} Holder;

static void put(Holder* holder, int value) {
    *holder->cell = value;
}

int main(void) {
    Holder holder;
    holder.cell = malloc(sizeof *holder.cell);
    *holder.cell = 1;
    printf("还回去之前读到的数是 %d\n", *holder.cell);

    free(holder.cell);
    put(&holder, 42);
    printf("还回去之后读到的数是 %d\n", *holder.cell);

    return 0;
}
