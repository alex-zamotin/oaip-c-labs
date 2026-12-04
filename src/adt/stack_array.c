#include "../../include/adt/stack.h"
#include <stdlib.h>

#define STACK_MAX_SIZE 256

/* Fixed-capacity array-based stack */
struct Stack {
	char data[STACK_MAX_SIZE];
	int top;
};

/* Allocate and initialize an empty stack */
struct Stack* stack_create(void) {
	struct Stack* st = (struct Stack*)malloc(sizeof(struct Stack));
	if (st != NULL) {
		st->top = 0;
	}
	return st;
}

/* Free stack memory */
void stack_destroy(struct Stack* st) {
	free(st);
}

/* Push a character onto the stack; returns 1 on success, 0 on overflow */
int stack_push(struct Stack* st, char value) {
	if (st == NULL || st->top >= STACK_MAX_SIZE) {
		return 0;
	}
	st->data[st->top++] = value;
	return 1;
}

/* Pop and return the top character; returns '\0' if empty */
char stack_pop(struct Stack* st) {
	if (st == NULL || st->top <= 0) {
		return '\0';
	}
	return st->data[--st->top];
}

/* Return 1 if the stack has no elements, 0 otherwise */
int stack_is_empty(const struct Stack* st) {
	return (st == NULL || st->top == 0);
}
