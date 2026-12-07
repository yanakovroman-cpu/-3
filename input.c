#include "input.h"
#include "stack.h"
#include <stdio.h>

int input_stack(stack **st) {
    int inp, new = 0, f = 0, f_m = 0;
    while ((inp = getchar()) != '\n') {
        if (inp >= '0' && inp <= '9') {
            new = new * 10 + (inp - '0');
            f = 1;
        }
        else if (inp == ' ' || inp == '\t') {
            if (f == 1) {
                if (f_m == 1) {
                    new = -1 * new;
                }
                push(st, new);
                f = 0;
                f_m = 0;
                new = 0;
            }
            continue;
        }
        else if (inp == '-' && f == 0) {
            f_m = 1;
        }
        else {
            return -1;
        }
    }
    if (f == 1) {
        push(st, f_m ? -1 * new : new);
        return 0;
    }

}