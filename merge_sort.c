#include "merge_sort.h"
#include <stdio.h>
#include <stdio.h>


int merge_sort(ELEM **stack) {
    if (*stack == NULL) {
        return STATUS_OK;
    }

    int value = 0, status = STATUS_OK;
    pop(stack, &value);

    if (*stack == NULL) {
        *stack = push(*stack, value, &status);
        return status;
    }

    ELEM *temp_stack_a = NULL, *temp_stack_b = NULL, *reversed = NULL, *next_stack;
    temp_stack_a = push(temp_stack_a, value, &status);

    while (status == STATUS_OK && *stack != NULL) {
        pop(stack, &value);
        next_stack = push(temp_stack_b, value, &status);
        if (status == STATUS_OK) { temp_stack_b = next_stack; }

        if (status == STATUS_OK && *stack != NULL) {
            pop(stack, &value);
            next_stack = push(temp_stack_a, value, &status);
            if (status == STATUS_OK) { temp_stack_a = next_stack; }
        }
    }

    if (status == STATUS_OK) {
        status = merge_sort(&temp_stack_a);
    }
    if (status == STATUS_OK) {
        status = merge_sort(&temp_stack_b);
    }

    while (status == STATUS_OK && (temp_stack_a != NULL || temp_stack_b != NULL)) {
        if (temp_stack_a == NULL) { pop(&temp_stack_b, &value); }
        else if (temp_stack_b == NULL) { pop(&temp_stack_a, &value); }
        else {
            int value_a = 0, value_b = 0;

            pop(&temp_stack_a, &value_a);
            pop(&temp_stack_b, &value_b);

            if (value_a <= value_b) {
                value = value_a;

                next_stack = push(temp_stack_b, value_b, &status);
                if (status == STATUS_OK) { temp_stack_b = next_stack; }
            }
            else {
                value = value_b;

                next_stack = push(temp_stack_a, value_a, &status);
                if (status == STATUS_OK) { temp_stack_a = next_stack; }
            }
        }

        if (status == STATUS_OK) {
            next_stack = push(reversed, value, &status);
            if (status == STATUS_OK) { reversed = next_stack; }
        }
    }

    while (status == STATUS_OK && reversed != NULL) {
        pop(&reversed, &value);
        next_stack = push(*stack, value, &status);
        if (status == STATUS_OK) { *stack = next_stack; }
    }

    clean(temp_stack_a);
    clean(temp_stack_b);
    clean(reversed);

    return status;
}