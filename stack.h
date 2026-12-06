#ifndef STACK_H
#define STACK_H

typedef struct stack{
    int *this;
    struct stack *prev;
} stack;

void push(struct stack **bot, int *top);
void pop(stack **bot, int *top);


#endif