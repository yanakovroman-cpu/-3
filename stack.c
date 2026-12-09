#include "stack.h"
#include <stdlib.h>

int push(stack **st, int value) {
    stack *new = (stack *) malloc(sizeof *new);
    if (new == NULL) {
        return -1;
    }
    new -> this = value;
    new -> prev = *st;
    *st = new;
    return 0;
}

void pop(stack **st, int *value) {
    stack *old = *st;
    *value = old -> this;
    *st = old -> prev;
    free(old);
}