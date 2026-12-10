#ifndef INPUT_H
#define INPUT_H

#include "stack.h"

int input_stack(stack **st);
int generation_stack(stack **st, int n);
int write_stack(stack **st, char name[], char type[]);

#endif