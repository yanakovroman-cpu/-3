#include "merge_sort.h"
#include <stdio.h>
#include <stdio.h>


int merge_sort(stack **st) {
    if (*st == NULL) {
        return 0;
    }

    int v = 0;
    pop(st, &v);

    if (*st == NULL) {
        return push(st, v);
    }

    stack *a = NULL, *b = NULL, *rev = NULL;
    int f = push(&a, v);

    while (f == 0 && *st != NULL) {
        pop(st, &v);
        f = push(&b, v);

        if (f == 0 && *st != NULL) {
            pop(st, &v);
            f = push(&a, v);
        }
    }

    if (f == 0) {
        f = merge_sort(&a);
    }
    if (f == 0) {
        f = merge_sort(&b);
    }

    if (f == 0) {
        int va = 0, vb = 0;
        int f_a = (a != NULL), f_b = (b != NULL);

        if (f_a) {
            pop(&a, &va);
        }

        if (f_b) {
            pop(&b, &vb);
        }

        while (f_a || f_b) {
            int fa = (f_a && (!f_b || va <= vb));
            f = push(&rev, fa ? va : vb);

            if (f == -1) {
                break;
            }

            if (fa) {
                f_a = a != NULL;
                if (f_a) {
                    pop(&a, &va);
                }
            } else {
                f_b = b != NULL;
                if (f_b) {
                    pop(&b, &vb);
                }
            }
        }
    }

    while (f == 0 && rev != NULL) {
        pop(&rev, &v);
        f = push(st, v);
    }

    while (a != NULL) {
        pop(&a, &v);
    }

    while(b != NULL) {
        pop(&b, &v);
    }

    while (rev != NULL) {
        pop(&rev, &v);
    }
}