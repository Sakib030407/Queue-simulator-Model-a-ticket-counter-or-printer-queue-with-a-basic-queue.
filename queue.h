
#ifndef QUEUE_H
#define QUEUE_H

#include <time.h>

#define CAPACITY 100
#define NAME_LEN 50
#define DEST_LEN 50

typedef struct {
    int token;
    char name[NAME_LEN];
    char destination[DEST_LEN];
    int service;       // 1 = Railway, 2 = Bus
    int priority;      // 1 = Emergency, 2 = Assistance, 3 = Senior, 4 = Normal
    time_t arrival;
} Passenger;

typedef struct {
    Passenger data[CAPACITY];
    int front;
    int rear;
    int count;
} Queue;

void initializeQueue(Queue *q);
int enqueue(Queue *q, Passenger p);
int dequeue(Queue *q, Passenger *p);
Passenger *getPassenger(Queue *q, int position);
int removeAt(Queue *q, int position, Passenger *removed);
int findNextPosition(Queue *q);
int effectivePriority(const Passenger *p);

#endif
