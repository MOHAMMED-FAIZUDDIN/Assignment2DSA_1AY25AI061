#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *root = NULL;

struct Node* create(int x) {
    struct Node *p = malloc(sizeof(struct Node));

    p->data = x;
    p->left = p->right = NULL;

    return p;
}

/* Insert a node */
void insert(int x) {
    struct Node *p = create(x);
    struct Node *t = root, *parent = NULL;

    if (root == NULL) {
        root = p;
        return;
    }

    while (t != NULL) {
        parent = t;

        if (x < t->data)
            t = t->left;
        else if (x > t->data)
            t = t->right;
        else {
            printf("Duplicate not allowed!\n");
            free(p);
            return;
        }
    }

    if (x < parent->data)
        parent->left = p;
    else
        parent->right = p;
}

/* Recursive search */
int searchRecursive(struct Node *t, int x) {
    if (t == NULL)
        return 0;

    if (t->data == x)
        return 1;

    if (x < t->data)
        return searchRecursive(t->left, x);

    return searchRecursive(t->right, x);
}

/* Iterative search */
int searchIterative(int x) {
    struct Node *t = root;

    while (t != NULL) {
        if (t->data == x)
            return 1;

        if (x < t->data)
            t = t->left;
        else
            t = t->right;
    }

    return 0;
}

/* Find maximum node in left subtree */
struct Node* largest(struct Node *t) {
    while (t->right != NULL)
        t = t->right;

    return t;
}

/* Delete a node */
struct Node* deleteNode(struct Node *t, int x) {
    struct Node *temp;

    if (t == NULL)
        return NULL;

    if (x < t->data)
        t->left = deleteNode(t->left, x);

    else if (x > t->data)
        t->right = deleteNode(t->right, x);

    else {
        if (t->left == NULL) {
            temp = t->right;
            free(t);
            return temp;
        }

        if (t->right == NULL) {
            temp = t->left;
            free(t);
            return temp;
        }

        temp = largest(t->left);
        t->data = temp->data;
        t->left = deleteNode(t->left, temp->data);
    }

    return t;
}

/* Inorder traversal */
void inorder(struct Node *t) {
    if (t != NULL) {
        inorder(t->left);
        printf("%d ", t->data);
        inorder(t->right);
    }
}

/* Minimum value */
int minimum(struct Node *t) {
    while (t->left != NULL)
        t = t->left;

    return t->data;
}

/* Maximum value */
int maximum(struct Node *t) {
    while (t->right != NULL)
        t = t->right;

    return t->data;
}

/* Height of BST */
int height(struct Node *t) {
    int l, r;

    if (t == NULL)
        return 0;

    l = height(t->left);
    r = height(t->right);

    return (l > r ? l : r) + 1;
}

/* Count nodes */
int count(struct Node *t) {
    if (t == NULL)
        return 0;

    return 1 + count(t->left) + count(t->right);
}

int main() {
    int choice, x;

    do {
        printf("\n\n1.Insert");
        printf("\n2.Recursive Search");
        printf("\n3.Iterative Search");
        printf("\n4.Delete");
        printf("\n5.Inorder");
        printf("\n6.Minimum and Maximum");
        printf("\n7.Height and Count");
        printf("\n0.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                insert(x);
                break;

            case 2:
                printf("Enter key: ");
                scanf("%d", &x);

                if (searchRecursive(root, x))
                    printf("Found\n");
                else
                    printf("Not found\n");
                break;

            case 3:
                printf("Enter key: ");
                scanf("%d", &x);

                if (searchIterative(x))
                    printf("Found\n");
                else
                    printf("Not found\n");
                break;

            case 4:
                printf("Enter key: ");
                scanf("%d", &x);

                if (searchIterative(x)) {
                    root = deleteNode(root, x);
                    printf("Deleted successfully\n");
                } else {
                    printf("Key not found\n");
                }
                break;

            case 5:
                printf("Inorder: ");
                inorder(root);
                break;

            case 6:
                if (root != NULL)
                    printf("Minimum = %d\nMaximum = %d",
                           minimum(root), maximum(root));
                else
                    printf("Tree is empty");
                break;

            case 7:
                printf("Height = %d\n", height(root));
                printf("Node Count = %d\n", count(root));
                break;

            case 0:
                printf("Exiting...");
                break;

            default:
                printf("Invalid choice");
        }

    } while (choice != 0);

    return 0;
}