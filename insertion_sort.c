#include "insertion_sort.h"
#include <stdio.h>


int insertion_sort(ELEM **stack) {
    ELEM *sorted = NULL, *next;
    int value, top, status = STATUS_OK;

    while (*stack != NULL && status == STATUS_OK) {
        pop(stack, &value);

        while (sorted != NULL && status == STATUS_OK) {
            pop(&sorted, &top);

            if (top >= value) {
                next = push(sorted, top, &status);
                if (status == STATUS_OK) {
                    sorted = next;
                }
                break;
            }

            next = push(*stack, top, &status);
            if (status == STATUS_OK) {
                *stack = next;
            }
        }

        if (status == STATUS_OK) {
            next = push(sorted, value, &status);
            if (status == STATUS_OK) {
                sorted = next;
            }
        }
    }

    if (status == STATUS_OK) {
        *stack = sorted;
    } else {
        clean(sorted);
    }

    return status;
}