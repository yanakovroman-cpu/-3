#include "input.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int input_stack(stack **st) {
    int inp, new = 0, f = 0, f_m = 0, f_f = 0, value = 0;
    stack *quick = NULL;
    while ((inp = getchar()) != '\n') {
        if (!f_f) {
            if (inp >= '0' && inp <= '9') {
                new = new * 10 + (inp - '0');
                f = 1;
            }
            else if (inp == ' ' || inp == '\t') {
                if (f == 1) {
                    if (f_m == 1) {
                        new = -1 * new;
                    }
                    if (push(&quick, new) == -1) {
                        f_f = 1;
                    }
                    f = 0;
                    f_m = 0;
                    new = 0;
                }
                continue;
            }
            else if (inp == '-' && f == 0 && f_m == 0) {
                f_m = 1;
            }
            else {
                f_f = 1;
            }
        }
    }
    if (f_f == 1 || (f_m == 1 && f == 0)) {
        int trash = 0;
        while (quick != NULL) { pop(&quick, &trash); }
        return -1;
    }
    if (f == 1) {
        if (push(&quick, f_m ? -1 * new : new) == -1) {
            return -1;
        }
    }
    while (quick != NULL) {
        pop(&quick, &value);
        if (push(st, value) == -1) {
            return -1;
        }
    }
    return 0;
}

int generation_stack(stack **st, int n) {
    srand(time(NULL));

    if (*st != NULL) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (push(st, (-5000 + rand() % 10000)) == -1) {
            return -1;
        }
    }
    
    return 0;
}


int write_stack(stack **st, char name[], char type[]) {
    FILE *file = fopen(name, type);
    if (file == NULL) {
        return -1;
    }

    stack *reversed = NULL;
    int value = 0, f = 0;

    while(*st != NULL) {
        pop(st, &value);
        if (f == 0 && fprintf(file, "%d%s", value, st != NULL ? " " : "\n") < 0) { f = -1;}
        if (push(&reversed, value) == -1) {
            return -1;
        }
    }

    fprintf(file, "\n");

    while (reversed != NULL) {
        pop(&reversed, &value);
        if (push(st, value) == -1) {
            return -1;
        }
    }

    if (fclose(file) == EOF) {
        f = -1;
    }
    return f;
}