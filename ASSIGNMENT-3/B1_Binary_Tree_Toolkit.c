
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node *createNode(char ch) {
    struct Node *p = malloc(sizeof(struct Node));

    p->data = ch;
    p->left = p->right = NULL;

    return p;
}

/* Build tree using level-order input */
struct Node *buildTree(char s[]) {
    struct Node *q[MAX], *root;
    int front = 0, rear = 0, i = 1;

    if (s[0] == '#' || s[0] == '\0')
        return NULL;

    root = createNode(s[0]);
    q[rear++] = root;

    while (front < rear && s[i] != '\0') {
        struct Node *p = q[front++];

        if (s[i] != '#') {
            p->left = createNode(s[i]);
            q[rear++] = p->left;
        }
        i++;

        if (s[i] == '\0')
            break;

        if (s[i] != '#') {
            p->right = createNode(s[i]);
            q[rear++] = p->right;
        }
        i++;
    }

    return root;
}

void preorder(struct Node *root) {
    if (root) {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct Node *root) {
    if (root) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

void postorder(struct Node *root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}

/* Iterative inorder using stack */
void iterativeInorder(struct Node *root) {
    struct Node *stack[MAX];
    struct Node *p = root;
    int top = -1;

    while (p || top != -1) {
        while (p) {
            stack[++top] = p;
            p = p->left;
        }

        p = stack[top--];
        printf("%c ", p->data);
        p = p->right;
    }
}

/* Level order using queue */
void levelOrder(struct Node *root) {
    struct Node *q[MAX];
    int front = 0, rear = 0;

    if (!root) return;

    q[rear++] = root;

    while (front < rear) {
        struct Node *p = q[front++];

        printf("%c ", p->data);

        if (p->left)
            q[rear++] = p->left;

        if (p->right)
            q[rear++] = p->right;
    }
}

int countNodes(struct Node *root) {
    if (!root) return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

int countLeaves(struct Node *root) {
    if (!root) return 0;

    if (!root->left && !root->right)
        return 1;

    return countLeaves(root->left)
         + countLeaves(root->right);
}

int countDegree2(struct Node *root) {
    if (!root) return 0;

    if (root->left && root->right)
        return 1 + countDegree2(root->left)
                 + countDegree2(root->right);

    return countDegree2(root->left)
         + countDegree2(root->right);
}

int height(struct Node *root) {
    int l, r;

    if (!root) return 0;

    l = height(root->left);
    r = height(root->right);

    return 1 + (l > r ? l : r);
}

int isFull(struct Node *root) {
    if (!root) return 1;

    if (!root->left && !root->right)
        return 1;

    if (root->left && root->right)
        return isFull(root->left)
             && isFull(root->right);

    return 0;
}

void freeTree(struct Node *root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    char s[MAX];
    struct Node *root;
    int nodes, leaves, degree2, h;
    int maxNodes = 1, i;

    printf("Enter level order (# for NULL): ");
    scanf("%99s", s);

    root = buildTree(s);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    levelOrder(root);

    nodes = countNodes(root);
    leaves = countLeaves(root);
    degree2 = countDegree2(root);
    h = height(root);

    for (i = 0; i < h; i++)
        maxNodes *= 2;

    maxNodes--;

    printf("\n\nTotal Nodes = %d", nodes);
    printf("\nLeaf Nodes = %d", leaves);
    printf("\nDegree 2 Nodes = %d", degree2);
    printf("\nHeight = %d", h);

    printf("\nn0 = n2 + 1: %s",
           leaves == degree2 + 1 ? "True" : "False");

    printf("\nMaximum Nodes = %d", maxNodes);

    printf("\nFull Binary Tree = %s\n",
           isFull(root) ? "Yes" : "No");

    freeTree(root);

    return 0;
}
