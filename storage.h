
#ifndef STORAGE_H
#define STORAGE_H

#include "queue.h"

#define TICKETS_FILE "tickets.csv"

void saveQueues(const Queue *railwayQueue,
                const Queue *busQueue);

void loadQueues(Queue *railwayQueue,
                Queue *busQueue,
                int *nextToken);

#endif
