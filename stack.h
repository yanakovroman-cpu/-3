#ifndef STACK_H
#define STACK_H

typedef struct stack{
    int this;
    struct stack *prev;
} stack;


void push(stack **st, int value);
void pop(stack **st, int *value);


#endif