
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void insertFront(int x) {
    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->next = head;
    head = p;
}

void insertEnd(int x) {
    struct Node *p = malloc(sizeof(struct Node));
    struct Node *t = head;

    p->data = x;
    p->next = NULL;

    if (head == NULL) {
        head = p;
        return;
    }

    while (t->next)
        t = t->next;

    t->next = p;
}

void insertAfter(int key, int x) {
    struct Node *t = head;

    while (t && t->data != key)
        t = t->next;

    if (t == NULL) {
        printf("Key not found!\n");
        return;
    }

    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->next = t->next;
    t->next = p;
}

void deleteKey(int key) {
    struct Node *t = head, *prev = NULL;

    while (t && t->data != key) {
        prev = t;
        t = t->next;
    }

    if (!t) {
        printf("Key not found!\n");
        return;
    }

    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;

    free(t);
    printf("Deleted successfully.\n");
}

void search(int key) {
    struct Node *t = head;
    int pos = 1;

    while (t) {
        if (t->data == key) {
            printf("Found at position %d\n", pos);
            return;
        }
        t = t->next;
        pos++;
    }

    printf("Not found!\n");
}

void display(void) {
    struct Node *t = head;

    while (t) {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

void length(void) {
    struct Node *t = head;
    int count = 0;

    while (t) {
        count++;
        t = t->next;
    }

    printf("Length = %d\n", count);
}

void invert(void) {
    struct Node *lead = NULL;
    struct Node *middle = head;
    struct Node *trail;

    while (middle) {
        trail = middle->next;
        middle->next = lead;
        lead = middle;
        middle = trail;
    }

    head = lead;
    printf("List inverted.\n");
}

void concatenate(void) {
    struct Node *second = NULL, *t, *p;
    int n, x, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &x);

        p = malloc(sizeof(struct Node));
        p->data = x;
        p->next = NULL;

        if (!second)
            second = p;
        else
            t->next = p;

        t = p;
    }

    if (!head)
        head = second;
    else {
        t = head;

        while (t->next)
            t = t->next;

        t->next = second;
    }

    printf("Chains concatenated.\n");
}

int main() {
    int ch, x, key;

    do {
        printf("\n1.Insert Front\n2.Insert End\n");
        printf("3.Insert After\n4.Delete\n5.Search\n");
        printf("6.Display\n7.Length\n8.Invert\n");
        printf("9.Concatenate\n0.Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                scanf("%d", &x);
                insertFront(x);
                break;

            case 2:
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                scanf("%d%d", &key, &x);
                insertAfter(key, x);
                break;

            case 4:
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 5:
                scanf("%d", &key);
                search(key);
                break;

            case 6: display(); break;
            case 7: length(); break;
            case 8: invert(); break;
            case 9: concatenate(); break;
        }

    } while (ch != 0);

    while (head) {
        struct Node *t = head;
        head = head->next;
        free(t);
    }

    return 0;
}
