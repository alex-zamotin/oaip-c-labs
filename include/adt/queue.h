#ifndef QUEUE_H
#define QUEUE_H

/* Handle for Queue ADT (FIFO) */
struct Queue;

/* Lifecycle management */
struct Queue* queue_create(void);
void queue_destroy(struct Queue* q);

/* Core operations: enqueue returns 1/0; dequeue returns '\0' if empty */
int queue_enqueue(struct Queue* q, char value);
char queue_dequeue(struct Queue* q);
int queue_is_empty(const struct Queue* q);

#endif // !QUEUE_H
