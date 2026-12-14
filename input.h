#ifndef INPUT_H
#define INPUT_H

#include "stack.h"

#define MAX_ROW_LENGTH 300000

int input_stack(ELEM **stack, int *length);
int generation_stack(ELEM **stack, int len, int *length);
int write_stack(ELEM **stack, char name[], char type[], int length);

#endif