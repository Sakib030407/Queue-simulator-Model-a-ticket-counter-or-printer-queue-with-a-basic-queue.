
#include "queue.h"
#include <time.h>

void initializeQueue(Queue *q)
{
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int enqueue(Queue *q, Passenger p)
{
    if (q->count == CAPACITY)
        return 0;

    q->rear = (q->rear + 1) % CAPACITY;
    q->data[q->rear] = p;
    q->count++;

    return 1;
}

int dequeue(Queue *q, Passenger *p)
{
    if (q->count == 0)
        return 0;

    *p = q->data[q->front];
    q->front = (q->front + 1) % CAPACITY;
    q->count--;

    if (q->count == 0)
        initializeQueue(q);

    return 1;
}

Passenger *getPassenger(Queue *q, int position)
{
    if (position < 0 || position >= q->count)
        return 0;

    return &q->data[(q->front + position) % CAPACITY];
}

int removeAt(Queue *q, int position, Passenger *removed)
{
    int i;

    if (position < 0 || position >= q->count)
        return 0;

    *removed = *getPassenger(q, position);

    for (i = position; i < q->count - 1; i++)
        *getPassenger(q, i) = *getPassenger(q, i + 1);

    q->rear = (q->rear - 1 + CAPACITY) % CAPACITY;
    q->count--;

    if (q->count == 0)
        initializeQueue(q);

    return 1;
}

int effectivePriority(const Passenger *p)
{
    int waitingMinutes =
        (int)(difftime(time(NULL), p->arrival) / 60);

    int priority = p->priority - waitingMinutes / 2;

    if (priority < 1)
        priority = 1;

    return priority;
}

int findNextPosition(Queue *q)
{
    int i;
    int bestPosition = 0;

    if (q->count == 0)
        return -1;

    int bestPriority = effectivePriority(getPassenger(q, 0));

    for (i = 1; i < q->count; i++) {
        int currentPriority =
            effectivePriority(getPassenger(q, i));

        if (currentPriority < bestPriority) {
            bestPriority = currentPriority;
            bestPosition = i;
        }
    }

    return bestPosition;
}
