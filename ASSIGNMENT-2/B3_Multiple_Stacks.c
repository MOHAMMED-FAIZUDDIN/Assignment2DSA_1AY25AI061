/* B3 - Multiple Stacks in a Single Array */

#include <stdio.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int boundary[MAX_STACKS], top[MAX_STACKS];
int count[MAX_STACKS];
int n, used = 0;

/* boundary[] stores each stack's starting position. */
void updateArrays(void) {
    int i, position = 0;

    for (i = 0; i < n; i++) {
        boundary[i] = position;
        top[i] = position + count[i] - 1;
        position += count[i];
    }
}

void displayMemory(void) {
    int i;

    updateArrays();

    printf("\nTop[]: ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary[]: ");
    for (i = 0; i < n; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (i < used)
            printf("%d ", memory[i]);
        else
            printf("_ ");
    }
    printf("\n");
}

/* Checks space and shifts later stack elements when needed. */
int stack_full(int stackNo) {
    if (used == MEMORY_SIZE) {
        printf("Memory full!\n");
        return 1;
    }

    printf("Free space available; neighbouring stacks can be shifted.\n");
    return 0;
}

void add(int stackNo, int item) {
    int position, i;

    if (stackNo < 0 || stackNo >= n) {
        printf("Invalid stack number!\n");
        return;
    }

    if (stack_full(stackNo))
        return;

    updateArrays();
    position = boundary[stackNo] + count[stackNo];

    /* Shift the later stacks one position to the right. */
    for (i = used; i > position; i--)
        memory[i] = memory[i - 1];

    memory[position] = item;
    count[stackNo]++;
    used++;

    printf("%d pushed into Stack %d.\n", item, stackNo);
    displayMemory();
}

void deleteStack(int stackNo) {
    int position, i;

    if (stackNo < 0 || stackNo >= n) {
        printf("Invalid stack number!\n");
        return;
    }

    if (count[stackNo] == 0) {
        printf("Stack is empty!\n");
        return;
    }

    updateArrays();
    position = top[stackNo];

    printf("Deleted: %d\n", memory[position]);

    /* Close the gap by shifting later stack elements left. */
    for (i = position; i < used - 1; i++)
        memory[i] = memory[i + 1];

    count[stackNo]--;
    used--;

    displayMemory();
}

int main(void) {
    int choice, stackNo, item, i;

    printf("Enter number of stacks (maximum %d): ", MAX_STACKS);
    scanf("%d", &n);

    if (n < 1 || n > MAX_STACKS) {
        printf("Invalid number of stacks!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
        count[i] = 0;

    do {
        printf("\n1. Push\n2. Pop\n3. Display Memory\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &stackNo);
                printf("Enter item: ");
                scanf("%d", &item);
                add(stackNo, item);
                break;

            case 2:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &stackNo);
                deleteStack(stackNo);
                break;

            case 3:
                displayMemory();
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}
