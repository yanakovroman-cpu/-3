#include "stack.h"
#include <stdlib.h>

ELEM *push(ELEM *stack, int value, int *status) {
    ELEM *new = (ELEM *) malloc(sizeof *new);
    if (new == NULL) {
        *status = STATUS_MEMORY_ERROR;
        return NULL;
    }
    new -> value = value;
    new -> next = stack;
    stack = new;
    *status = STATUS_OK;
    return stack;
}

void pop(ELEM **stack, int *value) {
    ELEM *old = *stack;
    *value = old -> value;
    *stack = old -> next;
    free(old);
}

void clean(ELEM *stack) {
    int trash = 0;
    while (stack != NULL) { pop(&stack, &trash); }
}
