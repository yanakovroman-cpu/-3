#ifndef STACK_H
#define STACK_H

#define STATUS_OK 0
#define STATUS_MEMORY_ERROR (-1)
#define STATUS_FILE_ERROR (-2)
#define STATUS_INVALID_INPUT (-3)
#define STATUS_STACK_NOT_EMPTY (-4)
#define STATUS_TIMER_ERROR (-5)

typedef struct ELEM{
    int value;
    struct ELEM *next;
} ELEM;


ELEM *push(ELEM *stack, int value, int *status);
void pop(ELEM **stack, int *value);
void clean(ELEM *stack);


#endif