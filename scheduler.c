#include <stdio.h>
#include <string.h>
#include "scheduler.h"
void swap(Task* a, Task* b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}
void initHeap(TaskHeap* heap) {
    heap->size = 0;
}
void heapifyUp(TaskHeap* heap, int index) {
    int parent = (index - 1) / 2;

    while (index > 0 && heap->tasks[index].priority > heap->tasks[parent].priority) {
        swap(&heap->tasks[index], &heap->tasks[parent]);
        index = parent;
        parent = (index - 1) / 2;
    }
}
void insertTask(TaskHeap* heap, Task newTask) {
    if (heap->size == MAX_TASKS) {
        printf("Heap is full! Cannot insert task.\n");
        return;
    }

    heap->tasks[heap->size] = newTask; 
    heapifyUp(heap, heap->size);       
    heap->size++;
}
void heapifyDown(TaskHeap* heap, int index) {
    int largest = index;

    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        if (left < heap->size &&
            heap->tasks[left].priority > heap->tasks[largest].priority) {
            largest = left;
        }

        if (right < heap->size &&
            heap->tasks[right].priority > heap->tasks[largest].priority) {
            largest = right;
        }
        if (largest == index) break;
        swap(&heap->tasks[index], &heap->tasks[largest]);
        index = largest;
    }
}
Task extractMax(TaskHeap* heap) {
    Task emptyTask = {"", -1};

    if (heap->size == 0) {
        printf("Heap is empty! No tasks to extract.\n");
        return emptyTask;
    }

    Task maxTask = heap->tasks[0];

    heap->tasks[0] = heap->tasks[heap->size - 1]; 
    heap->size--;

    heapifyDown(heap, 0); 

    return maxTask;
}
Task peek(TaskHeap* heap) {
    Task emptyTask = {"", -1};

    if (heap->size == 0) {
        printf("Heap is empty!\n");
        return emptyTask;
    }

    return heap->tasks[0];
}
int isEmpty(TaskHeap* heap) {
    return heap->size == 0;
}
