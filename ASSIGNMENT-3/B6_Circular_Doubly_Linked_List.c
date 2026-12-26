#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *llink, *rlink;
};

struct Node *head;

/* Create node */
struct Node* create(int x) {
    struct Node *p = malloc(sizeof(struct Node));

    p->data = x;
    p->llink = p->rlink = NULL;

    return p;
}

/* Insert after a given node */
void dinsert(struct Node *node, struct Node *newnode) {
    newnode->rlink = node->rlink;
    newnode->llink = node;

    node->rlink->llink = newnode;
    node->rlink = newnode;
}

/* Delete a given node */
void ddelete(struct Node *node, struct Node *deleted) {
    if (deleted == head) {
        printf("Cannot delete head node!\n");
        return;
    }

    node->rlink = deleted->rlink;
    deleted->rlink->llink = node;

    free(deleted);
}

/* Display forward */
void displayForward() {
    struct Node *p = head->rlink;

    printf("Forward: ");

    while (p != head) {
        printf("%d ", p->data);
        p = p->rlink;
    }

    printf("\n");
}

/* Display backward */
void displayBackward() {
    struct Node *p = head->llink;

    printf("Backward: ");

    while (p != head) {
        printf("%d ", p->data);
        p = p->llink;
    }

    printf("\n");
}

/* Verify links */
void verify() {
    struct Node *p = head;
    int valid = 1;

    do {
        if (p != p->llink->rlink ||
            p != p->rlink->llink) {
            valid = 0;
            break;
        }

        p = p->rlink;

    } while (p != head);

    if (valid)
        printf("List links are correct.\n");
    else
        printf("List links are incorrect.\n");
}

/* Search node */
struct Node* search(int x) {
    struct Node *p = head->rlink;

    while (p != head) {
        if (p->data == x)
            return p;

        p = p->rlink;
    }

    return NULL;
}

int main() {
    int choice, x, key;
    struct Node *p, *q;

    /* Create head node */
    head = create(0);
    head->llink = head;
    head->rlink = head;

    do {
        printf("\n1.Insert End");
        printf("\n2.Insert After");
        printf("\n3.Delete");
        printf("\n4.Display Forward");
        printf("\n5.Display Backward");
        printf("\n6.Verify");
        printf("\n0.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);

                p = create(x);
                dinsert(head->llink, p);

                break;

            case 2:
                printf("Enter key and value: ");
                scanf("%d%d", &key, &x);

                q = search(key);

                if (q == NULL)
                    printf("Key not found!\n");
                else {
                    p = create(x);
                    dinsert(q, p);
                }

                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &x);

                q = search(x);

                if (q == NULL)
                    printf("Node not found!\n");
                else
                    ddelete(q->llink, q);

                break;

            case 4:
                displayForward();
                break;

            case 5:
                displayBackward();
                break;

            case 6:
                verify();
                break;

            case 0:
                printf("Exiting...");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    while (head->rlink != head)
        ddelete(head, head->rlink);

    free(head);

    return 0;
}