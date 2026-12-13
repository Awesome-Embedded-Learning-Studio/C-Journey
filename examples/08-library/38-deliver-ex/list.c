#include "list.h"

#include <stdlib.h>

#define LIST_INITIAL_CAPACITY 4

struct list* list_new(void) {
    struct list* l = malloc(sizeof(struct list));
    if (l == NULL) {
        return NULL;
    }

    l->data = malloc(LIST_INITIAL_CAPACITY * sizeof(int));
    if (l->data == NULL) {
        free(l);
        return NULL;
    }

    l->size = 0;
    l->capacity = LIST_INITIAL_CAPACITY;
    return l;
}

void list_free(struct list* l) {
    if (l == NULL) {
        return;
    }

    free(l->data);
    free(l);
}

int list_push(struct list* l, int value) {
    if (l->size == l->capacity) {
        int new_capacity = l->capacity * 2;
        int* bigger = malloc((size_t)new_capacity * sizeof(int));
        if (bigger == NULL) {
            return 0;
        }

        for (int i = 0; i < l->size; i++) {
            bigger[i] = l->data[i];
        }

        free(l->data);
        l->data = bigger;
        l->capacity = new_capacity;
    }

    l->data[l->size] = value;
    l->size++;
    return 1;
}

int list_insert(struct list* l, int index, int value) {
    if (index < 0 || index > l->size) {
        return 0;
    }

    if (l->size == l->capacity) {
        int new_capacity = l->capacity * 2;
        int* bigger = malloc((size_t)new_capacity * sizeof(int));
        if (bigger == NULL) {
            return 0;
        }

        for (int i = 0; i < l->size; i++) {
            bigger[i] = l->data[i];
        }

        free(l->data);
        l->data = bigger;
        l->capacity = new_capacity;
    }

    for (int i = l->size; i > index; i--) {
        l->data[i] = l->data[i - 1];
    }

    l->data[index] = value;
    l->size++;
    return 1;
}

int list_get(const struct list* l, int index) {
    if (index < 0 || index >= l->size) {
        return 0;
    }

    return l->data[index];
}

int list_size(const struct list* l) {
    return l->size;
}
