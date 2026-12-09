#include "insertion_sort.h"
#include <stdio.h>


int insertion_sort(stack **st) {
    stack *temp1 = NULL, *temp2 = NULL;
    int value1 = 0, value2 = 0;
    while (*st != NULL) {
        pop(st, &value2);
        while (temp1 != NULL) {
            pop(&temp1, &value1);

            if (value1 <= value2) {
                if (push(&temp1, value1) == -1) { clean(temp1); clean(temp2); return -1;}
                break;
            }

            if (push(&temp2, value1) == -1) { clean(temp1); clean(temp2); return -1;}
        }

        if (push(&temp1, value2) == -1) { clean(temp1); clean(temp2); return -1;}

        while (temp2 != NULL) {
            pop(&temp2, &value1);
            if (push(&temp1, value1) == -1) { clean(temp1); clean(temp2); return -1;}
        }
    }

    while (temp1 != NULL) {
        pop(&temp1, &value2);
        if (push(st, value2) == -1) { clean(temp1); clean(temp2); return -1;}
    }
    return 0;
}