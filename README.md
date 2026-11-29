
# Railway and Bus Queue Management System

## Overview

A C-based terminal application for managing railway and bus ticket counter queues.

## Features

- Passenger registration
- Automatic token generation
- Separate railway and bus queues
- Circular queue implementation
- Priority-based passenger scheduling
- Waiting-time-based priority aging
- Ticket cancellation
- Passenger search
- CSV-based ticket storage
- Queue statistics

## Technologies

- C programming language
- C11
- Circular queue
- CSV file handling
- GCC compiler

## Compilation

```bash
gcc main.c queue.c storage.c -o queue_system
```

## Execution

Windows:

```bash
.\queue_system.exe
```

## Project Structure

- main.c: Main application and menu
- queue.h: Passenger and queue definitions
- queue.c: Queue operations
- storage.h: Storage declarations
- storage.c: CSV file handling
- tickets.csv: Ticket records
