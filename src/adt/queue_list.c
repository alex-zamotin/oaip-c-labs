#include "../../include/adt/queue.h"
#include <stdlib.h>

/* Single node of a linked-list queue */
struct QueueNode {
	char data;
	struct QueueNode* next;
};

/* Linked-list queue holding pointers to head and tail */
struct Queue {
	struct QueueNode* first;
	struct QueueNode* last;
};

/* Allocate and initialize an empty queue */
struct Queue* queue_create(void) {
	struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
	if (q != NULL) {
		q->first = NULL;
		q->last = NULL;
	}
	return q;
}

/* Free all remaining nodes and the queue handle */
void queue_destroy(struct Queue* q) {
	if (q == NULL) {
		return;
	}
	while (q->first != NULL) {
		struct QueueNode* del_node = q->first;
		q->first = q->first->next;
		free(del_node);
	}
	free(q);
}

/* Append a character to the tail; returns 1 on success, 0 on failure */
int queue_enqueue(struct Queue* q, char value) {
	if (q == NULL) {
		return 0;
	}
	struct QueueNode* node =
		(struct QueueNode*)malloc(sizeof(struct QueueNode));
	if (node == NULL) {
		return 0;
	}
	node->data = value;
	node->next = NULL;

	if (q->last == NULL) {
		q->first = node;
		q->last = node;
	}
	else {
		q->last->next = node;
		q->last = node;
	}
	return 1;
}

/* Remove and return the front character; returns '\0' if empty */
char queue_dequeue(struct Queue* q) {
	if (q == NULL || q->first == NULL) {
		return '\0';
	}
	char value = q->first->data;
	struct QueueNode* del_node = q->first;
	q->first = q->first->next;
	if (q->first == NULL) {
		q->last = NULL;
	}
	free(del_node);
	return value;
}

/* Return 1 if the queue has no elements, 0 otherwise */
int queue_is_empty(const struct Queue* q) {
	return (q == NULL || q->first == NULL);
}
