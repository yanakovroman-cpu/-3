#include "stack.h"
#include <stdlib.h>

void push(stack **bot, int *top) {
    stack *new = malloc(sizeof *new);
    new -> this = top;
    new -> prev = *bot;
    *bot = new;
}

void pop(stack **bot, int *top) {
    stack *old = *bot;
    *top = *old -> this;
    *bot = old -> prev;
    free(old);
}

