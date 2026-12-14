#include "tests.h"
#include "input.h"
#include "insertion_sort.h"
#include "merge_sort.h"
#include "stack.h"
#include <stdio.h>
#include <time.h>


int time_insertion_sort(ELEM **stack, double *seconds) {
    struct timespec start, end;
    int status;

    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        return STATUS_TIMER_ERROR;
    }
    status = insertion_sort(stack);
    if (status != STATUS_OK) {
        return status;
    }
    if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
        return STATUS_TIMER_ERROR;
    }

    *seconds = (end.tv_sec - start.tv_sec)
             + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    return STATUS_OK;
}


static int time_merge_sort(ELEM **stack, double *seconds) {
    struct timespec start, end;
    int status;

    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        return STATUS_TIMER_ERROR;
    }
    status = merge_sort(stack);
    if (status != STATUS_OK) {
        return status;
    }
    if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
        return STATUS_TIMER_ERROR;
    }

    *seconds = (end.tv_sec - start.tv_sec)
             + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    return STATUS_OK;
}


int run_tests(void) {
    ELEM *source, *insertion_stack, *merge_stack, *next;
    int i, step = 10, value, status = STATUS_OK;
    double time_insertion = 0.0, time_merge = 0.0;
    FILE *file = fopen("time_of_process.txt", "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(file, "Длина ряда    Сортировка вставками, с    Сортировка слиянием, с\n"
                      "----------    -----------------------    ----------------------\n") < 0) {
        status = STATUS_FILE_ERROR;
    }

    for (i = 10; i <= 50000 && status == STATUS_OK; i += step) {
        if (i == 100 || i == 1000 || i == 10000) {
            step *= 10;
        }

        source = NULL;
        insertion_stack = NULL;
        merge_stack = NULL;

        status = generation_stack(&source, i, NULL);

        while (status == STATUS_OK && source != NULL) {
            pop(&source, &value);

            next = push(insertion_stack, value, &status);
            if (status != STATUS_OK) {
                break;
            }
            insertion_stack = next;

            next = push(merge_stack, value, &status);
            if (status != STATUS_OK) {
                break;
            }
            merge_stack = next;
        }
        clean(source);

        if (status == STATUS_OK) {
            status = time_insertion_sort(&insertion_stack, &time_insertion);
        }
        if (status == STATUS_OK) {
            status = time_merge_sort(&merge_stack, &time_merge);
        }
        clean(insertion_stack);
        clean(merge_stack);

        if (status != STATUS_OK) {
            break;
        }
        if (fprintf(file, "%10d    %23.9f    %22.9f\n", i, time_insertion, time_merge) < 0) {
            status = STATUS_FILE_ERROR;
        }
    }

    if (fclose(file) == EOF && status == STATUS_OK) {
        status = STATUS_FILE_ERROR;
    }
    return status;
}
