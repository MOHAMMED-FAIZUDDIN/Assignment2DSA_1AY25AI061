/* B2 - Print Spooler using Circular Queue */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[30];
} Job;

typedef struct {
    Job *data;
    int front, rear, count, capacity;
} Queue;

void initQueue(Queue *q) {
    q->capacity = 4;
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    q->data = malloc(q->capacity * sizeof(Job));
}

void resizeQueue(Queue *q) {
    int oldCapacity = q->capacity;
    int newCapacity = oldCapacity * 2;
    Job *temp = malloc(newCapacity * sizeof(Job));
    int i;

    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    for (i = 0; i < q->count; i++)
        temp[i] = q->data[(q->front + i) % q->capacity];

    free(q->data);
    q->data = temp;
    q->capacity = newCapacity;
    q->front = 0;
    q->rear = q->count - 1;

    printf("Queue capacity increased from %d to %d\n",
           oldCapacity, newCapacity);
}

void addJob(Queue *q) {
    Job job;

    if (q->count == q->capacity)
        resizeQueue(q);

    if (q->count == q->capacity)
        return;

    printf("Enter job ID: ");
    scanf("%d", &job.id);

    printf("Enter job name: ");
    scanf(" %29[^\n]", job.name);

    q->rear = (q->rear + 1) % q->capacity;
    q->data[q->rear] = job;
    q->count++;

    printf("Job added successfully.\n");
}

void processJob(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }

    printf("Processing Job: %d - %s\n",
           q->data[q->front].id, q->data[q->front].name);

    q->front = (q->front + 1) % q->capacity;
    q->count--;

    if (q->count == 0) {
        q->front = 0;
        q->rear = -1;
    }
}

void displayQueue(Queue *q) {
    int i, index;

    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nPrint Jobs:\n");
    for (i = 0; i < q->count; i++) {
        index = (q->front + i) % q->capacity;
        printf("%d - %s\n", q->data[index].id,
               q->data[index].name);
    }
}

void showStatus(Queue *q) {
    printf("Front = %d, Rear = %d, Capacity = %d\n",
           q->front, q->rear, q->capacity);
}

int main(void) {
    Queue q;
    int choice;

    initQueue(&q);
    if (q.data == NULL)
        return 1;

    do {
        printf("\n1. Add Job\n2. Process Job\n");
        printf("3. Display Queue\n4. Show Front, Rear and Capacity\n");
        printf("5. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addJob(&q); break;
            case 2: processJob(&q); break;
            case 3: displayQueue(&q); break;
            case 4: showStatus(&q); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);

    free(q.data);
    return 0;
}
