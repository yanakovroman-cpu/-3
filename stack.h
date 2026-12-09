#ifndef STACK_H
#define STACK_H

typedef struct stack{
    int this;
    struct stack *prev;
} stack;


int push(stack **st, int value);
void pop(stack **st, int *value);
void clean(stack *st);
int view_stack(stack **st);


#endif