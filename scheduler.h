#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_TASKS 100

typedef struct {
    char name[50];
    int priority;  // Lower number = lower priority, higher = more important
} Task;

typedef struct {
    Task tasks[MAX_TASKS];  // Array-based heap
    int size;               // Current number of tasks
} TaskHeap;

// Function prototypes
void initHeap(TaskHeap* heap);
void insertTask(TaskHeap* heap, Task newTask);
Task extractMax(TaskHeap* heap);
Task peek(TaskHeap* heap);
int isEmpty(TaskHeap* heap);

#endif
