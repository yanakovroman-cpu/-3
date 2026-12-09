#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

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

void clean(stack *st) {
    int trash = 0;
    while (st != NULL) { pop(&st, &trash); }
}


int view_stack(stack **st) {
    stack *temp = NULL;
    int value = 0;
    while (*st != NULL) {
        pop(st, &value);
        printf("%d ", value);
        if (push(&temp, value) == -1) { clean(temp); return -1;}
    }
    while (temp != NULL) {
        pop(&temp, &value);
        if (push(st, value) == -1) { clean(temp); return -1;}
    }
}