
#include "storage.h"
#include <stdio.h>

void saveQueues(const Queue *railwayQueue,
                const Queue *busQueue)
{
    FILE *fp = fopen(TICKETS_FILE, "w");

    if (fp == NULL) {
        printf("Error: Could not save ticket data.\n");
        return;
    }

    fprintf(fp,
            "token,name,destination,service,priority,arrival\n");

    const Queue *queues[] = { railwayQueue, busQueue };

    for (int k = 0; k < 2; k++) {
        const Queue *q = queues[k];

        for (int i = 0; i < q->count; i++) {
            int index = (q->front + i) % CAPACITY;
            const Passenger *p = &q->data[index];

            fprintf(fp, "%d,%s,%s,%d,%d,%lld\n",
                    p->token,
                    p->name,
                    p->destination,
                    p->service,
                    p->priority,
                    (long long)p->arrival);
        }
    }

    fclose(fp);
}

void loadQueues(Queue *railwayQueue,
                Queue *busQueue,
                int *nextToken)
{
    FILE *fp = fopen(TICKETS_FILE, "r");
    char line[256];

    if (fp == NULL)
        return;

    fgets(line, sizeof(line), fp);  // Skip header

    while (fgets(line, sizeof(line), fp)) {
        Passenger p;
        long long arrival;

        if (sscanf(line, "%d,%49[^,],%49[^,],%d,%d,%lld",
                   &p.token,
                   p.name,
                   p.destination,
                   &p.service,
                   &p.priority,
                   &arrival) != 6)
            continue;

        p.arrival = (time_t)arrival;

        if (p.token >= *nextToken)
            *nextToken = p.token + 1;

        if (p.service == 1)
            enqueue(railwayQueue, p);
        else if (p.service == 2)
            enqueue(busQueue, p);
    }

    fclose(fp);
}
