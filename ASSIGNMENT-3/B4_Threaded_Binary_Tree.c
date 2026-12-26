#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data;
    int left_thread, right_thread;
    struct Node *left, *right;
} Node;

Node *head, *previous = NULL;

Node* create(char x) {
    Node *p = malloc(sizeof(Node));

    p->data = x;
    p->left = p->right = NULL;
    p->left_thread = p->right_thread = 0;

    return p;
}

/* Build ordinary tree from level-order input */
Node* buildTree(char s[]) {
    Node *root, *queue[100], *p;
    int front = 0, rear = 0, i = 1;

    if (s[0] == '#' || s[0] == '\0')
        return NULL;

    root = create(s[0]);
    queue[rear++] = root;

    while (front < rear && s[i] != '\0') {
        p = queue[front++];

        if (s[i] != '#') {
            p->left = create(s[i]);
            queue[rear++] = p->left;
        }
        i++;

        if (s[i] != '\0' && s[i] != '#') {
            p->right = create(s[i]);
            queue[rear++] = p->right;
        }
        i++;
    }

    return root;
}

/* Convert ordinary tree into threaded tree */
void threadTree(Node *p) {
    if (p == NULL)
        return;

    threadTree(p->left);

    if (p->left == NULL) {
        p->left = previous;
        p->left_thread = 1;
    }

    if (previous != NULL && previous->right == NULL) {
        previous->right = p;
        previous->right_thread = 1;
    }

    previous = p;

    threadTree(p->right);
}

/* Find inorder successor */
Node* insucc(Node *p) {
    Node *q = p->right;

    if (p->right_thread == 1)
        return q;

    while (q->left_thread == 0)
        q = q->left;

    return q;
}

/* Inorder traversal without recursion or stack */
void tinorder() {
    Node *p = head->left;

    while (p != head) {
        printf("%c ", p->data);
        p = insucc(p);
    }
}

/* Insert child to the right of parent */
void insert_right(Node *parent, Node *child) {
    Node *old;

    if (parent->right_thread == 1) {
        child->right = parent->right;
        child->right_thread = 1;
    } else {
        old = parent->right;

        child->right = old;
        child->right_thread = 0;

        Node *p = old;

        while (p->left_thread == 0)
            p = p->left;

        p->left = child;
    }

    child->left = parent;
    child->left_thread = 0;

    parent->right = child;
    parent->right_thread = 0;
}

/* Find node by character */
Node* findNode(char x) {
    Node *p = head->left;

    while (p != head) {
        if (p->data == x)
            return p;

        p = insucc(p);
    }

    return NULL;
}

/* Display links of every node */
void displayLinks() {
    Node *p = head->left;

    while (p != head) {
        printf("\nNode %c:", p->data);

        if (p->left_thread)
            printf(" Left Thread = %c",
                   p->left->data);
        else
            printf(" Left Child = %c",
                   p->left->data);

        if (p->right_thread)
            printf(" | Right Thread = %c",
                   p->right->data);
        else
            printf(" | Right Child = %c",
                   p->right->data);

        p = insucc(p);
    }
}

int main() {
    char input[100], parent, child;
    int choice, nullCount = 0, nodes = 0;
    Node *root, *p;

    printf("Enter level-order tree (# for NULL): ");
    scanf("%99s", input);

    root = buildTree(input);

    if (root == NULL) {
        printf("Empty tree\n");
        return 0;
    }

    /* Count nodes and NULL links before threading */
    {
        Node *queue[100];
        int front = 0, rear = 0;

        queue[rear++] = root;

        while (front < rear) {
            p = queue[front++];
            nodes++;

            if (p->left)
                queue[rear++] = p->left;
            else
                nullCount++;

            if (p->right)
                queue[rear++] = p->right;
            else
                nullCount++;
        }
    }

    /* Create head node */
    head = create('#');
    head->left = root;
    head->right = head;
    head->right_thread = 1;

    previous = head;
    threadTree(root);

    previous->right = head;
    previous->right_thread = 1;

    printf("\nInorder Traversal: ");
    tinorder();

    printf("\n\nNULL Links before threading = %d", nullCount);
    printf("\nThreads after threading = %d", nullCount);

    printf("\n\nThreaded Links:");
    displayLinks();

    do {
        printf("\n\n1. Insert Right");
        printf("\n2. Inorder Traversal");
        printf("\n3. Display Links");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter parent and child: ");
                scanf(" %c %c", &parent, &child);

                p = findNode(parent);

                if (p == NULL)
                    printf("Parent not found!");
                else {
                    Node *newNode = create(child);
                    insert_right(p, newNode);
                    nodes++;

                    printf("Node inserted successfully.");
                }
                break;

            case 2:
                printf("Inorder: ");
                tinorder();
                break;

            case 3:
                displayLinks();
                break;

            case 0:
                printf("Exiting...");
                break;

            default:
                printf("Invalid choice!");
        }

    } while (choice != 0);

    return 0;
}