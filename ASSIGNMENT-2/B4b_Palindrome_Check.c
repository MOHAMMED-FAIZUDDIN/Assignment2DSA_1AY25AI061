
#include <stdio.h>
#include <stdlib.h>

struct Node {
    char data;
    struct Node *next;
};

struct Node *top = NULL;
struct Node *front = NULL;
struct Node *rear = NULL;

void push(char ch) {
    struct Node *p = malloc(sizeof(struct Node));

    p->data = ch;
    p->next = top;
    top = p;
}

void enqueue(char ch) {
    struct Node *p = malloc(sizeof(struct Node));

    p->data = ch;
    p->next = NULL;

    if (rear == NULL)
        front = rear = p;
    else {
        rear->next = p;
        rear = p;
    }
}

char pop(void) {
    struct Node *t = top;
    char ch = t->data;

    top = top->next;
    free(t);

    return ch;
}

char dequeue(void) {
    struct Node *t = front;
    char ch = t->data;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(t);
    return ch;
}

int main() {
    char word[100];
    int i, flag = 1;

    printf("Enter a word: ");
    scanf("%99s", word);

    for (i = 0; word[i] != '\0'; i++) {
        push(word[i]);
        enqueue(word[i]);
    }

    while (top != NULL && front != NULL) {
        if (pop() != dequeue())
            flag = 0;
    }

    if (flag)
        printf("Palindrome\n");
    else
        printf("Not a Palindrome\n");

    return 0;
}
