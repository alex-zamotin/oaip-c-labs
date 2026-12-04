#ifndef STACK_H
#define STACK_H

/* Handle for Stack ADT (LIFO) */
struct Stack;

/* Lifecycle management */
struct Stack* stack_create(void);
void stack_destroy(struct Stack* st);

/* Core operations: push returns 1/0; pop returns '\0' if empty */
int stack_push(struct Stack* st, char value);
char stack_pop(struct Stack* st);
int stack_is_empty(const struct Stack* st);

#endif // !STACK_H
