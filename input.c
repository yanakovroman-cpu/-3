#include "input.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

int input_stack(stack **st) {
    int inp, new = 0, f = 0, f_m = 0, f_f = 0;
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
    *st = quick;
    return 0;
}

static stack *reverse_stack(stack *st){
    
}


int w_and_i_stack(stack **st) {
    if (input_stack(st) == -1) {
        return -1;
    }

    FILE *file = fopen("last_stack.txt", "w");
    if (file == NULL) {
        return -1;
    }

    stack *reversed = NULL;
    int value = 0;

    while(*st != NULL) {
        pop(st, &value);
        if (push(&reversed, value) == -1) {
            return -1;
        }
    }

    int f = 0;
    while (reversed != NULL) {
        pop(&reversed, &value);

        if (f == 0 && fprintf(file, "%d%s", value, reversed != NULL ? " " : "\n") < 0) { f = -1;}

        if (push(st, value) == -1) {
            return -1;
        }
    }

    if (fclose(file) == EOF) {
        f = -1;
    }
    return f;
}

