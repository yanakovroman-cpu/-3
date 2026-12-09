#include "stack.h"
#include <stdlib.h>

void push(stack **st, int value) {
    stack *new = malloc(sizeof *new);
    new -> this = value;
    new -> prev = *st;
    *st = new;
}

void pop(stack **st, int *value) {
    stack *old = *st;
    *value = old -> this;
    *st = old -> prev;
    free(old);
}