#include "input.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

int input_stack(ELEM **stack, int *length) {
    int ascii_value, temp_value1 = 0, temp_value2 = 0;
    int mark_of_written = 0, mark_of_minus = 0;
    int mark_of_error = STATUS_OK, status = STATUS_OK;
    ELEM *temp_stack = NULL, *next_stack;

    *length = 0;
    while ((ascii_value = getchar()) != '\n') {
        if (mark_of_error == STATUS_OK) {
            if (ascii_value >= '0' && ascii_value <= '9') {
                if (((INT_MAX - (ascii_value - '0')) / 10) < temp_value1) {
                    mark_of_error = STATUS_INVALID_INPUT;
                    continue;
                }
                temp_value1 = temp_value1 * 10 + (ascii_value - '0');
                mark_of_written = 1;
            }
            else if (ascii_value == ' ' || ascii_value == '\t') {
                if (mark_of_minus == 1 && mark_of_written == 0) {
                    mark_of_error = STATUS_INVALID_INPUT;
                    continue;
                }
                if (mark_of_written == 1) {
                    if (mark_of_minus == 1) {
                        temp_value1 = -1 * temp_value1;
                    }
                    next_stack = push(temp_stack, temp_value1, &status);
                    if (status == STATUS_MEMORY_ERROR) {
                        mark_of_error = STATUS_MEMORY_ERROR;
                    } else {
                        temp_stack = next_stack;
                    }
                    mark_of_written = 0;
                    mark_of_minus = 0;
                    temp_value1 = 0;
                }
                continue;
            }
            else if (ascii_value == '-' && mark_of_written == 0 && mark_of_minus == 0) {
                mark_of_minus = 1;
            }
            else {
                mark_of_error = STATUS_INVALID_INPUT;
            }
        }
    }
    if (mark_of_error != STATUS_OK || (mark_of_minus == 1 && mark_of_written == 0)) {
        clean(temp_stack);
        return mark_of_error != STATUS_OK ? mark_of_error : STATUS_INVALID_INPUT;
    }
    if (mark_of_written == 1) {
        next_stack = push(temp_stack, mark_of_minus ? -1 * temp_value1 : temp_value1, &status);
        if (status == STATUS_MEMORY_ERROR) {
            clean(temp_stack);
            return STATUS_MEMORY_ERROR;
        }
        temp_stack = next_stack;
    }
    if (temp_stack == NULL) {
        return STATUS_INVALID_INPUT;
    }
    while (temp_stack != NULL) {
        pop(&temp_stack, &temp_value2);
        // Считаем цифры, знак и один пробел между соседними числами.
        *length += snprintf(NULL, 0, "%d", temp_value2) + (temp_stack != NULL);
        if (*length > MAX_ROW_LENGTH) {
            clean(temp_stack);
            clean(*stack);
            *stack = NULL;
            return STATUS_INVALID_INPUT;
        }
        next_stack = push(*stack, temp_value2, &status);
        if (status == STATUS_MEMORY_ERROR) {
            clean(temp_stack);
            return STATUS_MEMORY_ERROR;
        }
        *stack = next_stack;
    }
    return STATUS_OK;
}

int generation_stack(ELEM **stack, int len, int *length) {
    int i, value, status = STATUS_OK;
    ELEM *next = NULL;

    srand(time(NULL));

    if (len < 1) {
        return STATUS_INVALID_INPUT;
    }

    if (*stack != NULL) {
        return STATUS_STACK_NOT_EMPTY;
    }

    if (length != NULL) {
        *length = 0;
    }
    for (i = 0; i < len; i++) {
        value = -5000 + rand() % 10000;
        if (length != NULL) {
            *length += snprintf(NULL, 0, "%d", value) + (i > 0);
            if (*length > MAX_ROW_LENGTH) {
                return STATUS_INVALID_INPUT;
            }
        }
        next = push(*stack, value, &status);
        if (status == STATUS_MEMORY_ERROR) {
            return STATUS_MEMORY_ERROR;
        }
        *stack = next;
    }
    return STATUS_OK;
}


int write_stack(ELEM **stack, char name[], char type[], int length) {
    ELEM *reversed_stack = NULL, *next_stack;
    int temp_value2 = 0, mark_of_written = STATUS_OK, status = STATUS_OK;
    FILE *file = fopen(name, type);

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    if (type[0] == 'w' && fprintf(file, "%d\n", length) < 0) {
        fclose(file);
        return STATUS_FILE_ERROR;
    }

    while(*stack != NULL) {
        pop(stack, &temp_value2);
        if (mark_of_written == STATUS_OK && fprintf(file, "%d%s", temp_value2, *stack != NULL ? " " : "") < 0) { mark_of_written = STATUS_FILE_ERROR;}
        next_stack = push(reversed_stack, temp_value2, &status);
        if (status == STATUS_MEMORY_ERROR) {
            clean(reversed_stack);
            fclose(file);
            return STATUS_MEMORY_ERROR;
        }
        reversed_stack = next_stack;
    }

    if (fprintf(file, "\n") < 0) {
        mark_of_written = STATUS_FILE_ERROR;
    }

    while (reversed_stack != NULL) {
        pop(&reversed_stack, &temp_value2);
        next_stack = push(*stack, temp_value2, &status);
        if (status == STATUS_MEMORY_ERROR) {
            clean(reversed_stack);
            fclose(file);
            return STATUS_MEMORY_ERROR;
        }
        *stack = next_stack;
    }

    if (fclose(file) == EOF) {
        mark_of_written = STATUS_FILE_ERROR;
    }
    return mark_of_written;
}