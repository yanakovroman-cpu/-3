#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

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


int view_stack(ELEM **stack) {
    ELEM *temp = NULL, *next;
    int value = 0, status = STATUS_OK;
    while (*stack != NULL) {
        pop(stack, &value);
        printf("%d ", value);
        next = push(temp, value, &status);
        if (status == STATUS_MEMORY_ERROR) { clean(temp); return STATUS_MEMORY_ERROR;}
        temp = next;
    }
    while (temp != NULL) {
        pop(&temp, &value);
        next = push(*stack, value, &status);
        if (status == STATUS_MEMORY_ERROR) { clean(temp); return STATUS_MEMORY_ERROR;}
        *stack = next;
    }
    return STATUS_OK;
}