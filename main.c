
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "queue.h"
#include "storage.h"

Queue railwayQueue;
Queue busQueue;

int nextToken = 1;

/* Read a complete line from the user */
void readLine(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
}

/* Read and validate an integer */
int readInt(const char *prompt, int min, int max)
{
    char line[100];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof(line));

        value = strtol(line, &end, 10);

        if (end != line && *end == '\0' &&
            value >= min && value <= max)
            return (int)value;

        printf("Invalid input. Enter a number from %d to %d.\n",
               min, max);
    }
}

/* Register a passenger */
void registerPassenger(void)
{
    Passenger p;
    Queue *q;

    printf("\n1. Railway\n2. Bus\n");

    p.service = readInt("Select service: ", 1, 2);

    q = (p.service == 1) ? &railwayQueue : &busQueue;

    if (q->count == CAPACITY) {
        printf("Selected queue is full.\n");
        return;
    }

    readLine("Passenger name: ", p.name, sizeof(p.name));
    readLine("Destination: ", p.destination, sizeof(p.destination));

    if (strlen(p.name) == 0 || strlen(p.destination) == 0) {
        printf("Name and destination cannot be empty.\n");
        return;
    }

    printf("\nPriority:\n");
    printf("1. Emergency\n");
    printf("2. Assistance required\n");
    printf("3. Senior citizen\n");
    printf("4. Normal\n");

    p.priority = readInt("Select priority: ", 1, 4);
    p.token = nextToken++;
    p.arrival = time(NULL);

    enqueue(q, p);

    saveQueues(&railwayQueue, &busQueue);

    printf("\nRegistration successful!\n");
    printf("Your token number is T%04d\n", p.token);
}

/* Display a waiting queue */
void displayQueue(Queue *q, const char *serviceName)
{
    printf("\n--- %s Waiting Queue ---\n", serviceName);

    if (q->count == 0) {
        printf("No passengers waiting.\n");
        return;
    }

    printf("%-8s %-20s %-20s %-10s %-10s\n",
           "Token", "Name", "Destination", "Priority", "Waiting");

    for (int i = 0; i < q->count; i++) {
        Passenger *p = getPassenger(q, i);

        int waiting =
            (int)(difftime(time(NULL), p->arrival) / 60);

        printf("T%04d   %-20s %-20s %-10d %-10d\n",
               p->token,
               p->name,
               p->destination,
               p->priority,
               waiting);
    }
}

/* Serve the next passenger */
void servePassenger(void)
{
    int service;
    int position;
    Queue *q;
    Passenger p;

    printf("\n1. Railway\n2. Bus\n");

    service = readInt("Select service counter: ", 1, 2);

    q = (service == 1) ? &railwayQueue : &busQueue;

    position = findNextPosition(q);

    if (position == -1) {
        printf("No passengers waiting.\n");
        return;
    }

    removeAt(q, position, &p);

    printf("\nPassenger served successfully!\n");
    printf("Token: T%04d\n", p.token);
    printf("Name: %s\n", p.name);
    printf("Destination: %s\n", p.destination);
    printf("Service: %s\n",
           service == 1 ? "Railway" : "Bus");

    saveQueues(&railwayQueue, &busQueue);
}

/* Cancel a waiting ticket */
void cancelTicket(void)
{
    int token;

    token = readInt("Enter token number (without T): ",
                    1, 999999);

    Queue *queues[] = { &railwayQueue, &busQueue };

    for (int k = 0; k < 2; k++) {
        Queue *q = queues[k];

        for (int i = 0; i < q->count; i++) {
            Passenger *p = getPassenger(q, i);

            if (p->token == token) {
                Passenger removed;

                removeAt(q, i, &removed);

                saveQueues(&railwayQueue, &busQueue);

                printf("Ticket T%04d cancelled successfully.\n",
                       removed.token);
                return;
            }
        }
    }

    printf("Waiting ticket not found.\n");
}

/* Search for a passenger */
void searchPassenger(void)
{
    int token;

    token = readInt("Enter token number (without T): ",
                    1, 999999);

    Queue *queues[] = { &railwayQueue, &busQueue };

    for (int k = 0; k < 2; k++) {
        Queue *q = queues[k];

        for (int i = 0; i < q->count; i++) {
            Passenger *p = getPassenger(q, i);

            if (p->token == token) {
                printf("\nPassenger found!\n");
                printf("Token: T%04d\n", p->token);
                printf("Name: %s\n", p->name);
                printf("Destination: %s\n", p->destination);
                printf("Service: %s\n",
                       p->service == 1 ? "Railway" : "Bus");
                printf("Priority: %d\n", p->priority);
                return;
            }
        }
    }

    printf("Passenger not found in waiting queues.\n");
}

/* Display queue statistics */
void displayReports(void)
{
    printf("\n--- Queue Report ---\n");

    printf("Railway passengers waiting: %d\n",
           railwayQueue.count);

    printf("Bus passengers waiting: %d\n",
           busQueue.count);

    printf("Total passengers waiting: %d\n",
           railwayQueue.count + busQueue.count);
}

/* Main menu */
void displayMenu(void)
{
    printf("\n========================================\n");
    printf(" RAILWAY AND BUS QUEUE MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    printf("1. Register Passenger\n");
    printf("2. Display Waiting Queues\n");
    printf("3. Serve Next Passenger\n");
    printf("4. Cancel Ticket\n");
    printf("5. Search Passenger\n");
    printf("6. Generate Report\n");
    printf("0. Exit\n");
}

int main(void)
{
    int choice;

    initializeQueue(&railwayQueue);
    initializeQueue(&busQueue);

    loadQueues(&railwayQueue, &busQueue, &nextToken);

    printf("Queue Management System started.\n");

    do {
        displayMenu();

        choice = readInt("Enter your choice: ", 0, 6);

        switch (choice) {
            case 1:
                registerPassenger();
                break;

            case 2:
                displayQueue(&railwayQueue, "Railway");
                displayQueue(&busQueue, "Bus");
                break;

            case 3:
                servePassenger();
                break;

            case 4:
                cancelTicket();
                break;

            case 5:
                searchPassenger();
                break;

            case 6:
                displayReports();
                break;

            case 0:
                saveQueues(&railwayQueue, &busQueue);
                printf("Data saved. Thank you!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
