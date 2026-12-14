#ifndef INPUT_H
#define INPUT_H

#include "stack.h"

int input_stack(ELEM **stack);
int generation_stack(ELEM **stack, int len);
int write_stack(ELEM **stack, char name[], char type[]);

#endif