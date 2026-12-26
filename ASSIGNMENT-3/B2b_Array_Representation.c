#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

struct Node
{
    char data;
    struct Node *left, *right;
};

char tree[MAX];
int maxIndex = 0;

struct Node *buildTree(char pre[], char in[], int start, int end, int *pos)
{
    if (start > end)
        return NULL;

    struct Node *root = malloc(sizeof(struct Node));
    root->data = pre[(*pos)++];
    root->left = root->right = NULL;

    int i;
    for (i = start; i <= end; i++)
        if (in[i] == root->data)
            break;

    root->left = buildTree(pre, in, start, i - 1, pos);
    root->right = buildTree(pre, in, i + 1, end, pos);

    return root;
}

void toArray(struct Node *root, int index)
{
    if (root == NULL || index >= MAX)
        return;

    tree[index] = root->data;

    if (index > maxIndex)
        maxIndex = index;

    toArray(root->left, 2 * index);
    toArray(root->right, 2 * index + 1);
}

struct Node *getNode(struct Node *root, int index, int current)
{
    if (root == NULL)
        return NULL;

    if (current == index)
        return root;

    if (index < current * 2)
        return getNode(root->left, index, current * 2);

    return getNode(root->right, index, current * 2 + 1);
}

void showNode(char message[], struct Node *node)
{
    printf("%s", message);

    if (node == NULL)
        printf("NULL\n");
    else
        printf("%c\n", node->data);
}

int main()
{
    char pre[100], in[100];
    int pos = 0, i, index, used = 0;

    printf("Enter preorder: ");
    scanf("%99s", pre);

    printf("Enter inorder: ");
    scanf("%99s", in);

    if (strlen(pre) != strlen(in))
    {
        printf("Invalid traversals.\n");
        return 0;
    }

    for (i = 0; pre[i] != '\0'; i++)
    {
        if (strchr(in, pre[i]) == NULL)
        {
            printf("Invalid traversals.\n");
            return 0;
        }
    }

    struct Node *root =
        buildTree(pre, in, 0, strlen(in) - 1, &pos);

    toArray(root, 1);

    printf("\nArray Representation:\n");

    for (i = 1; i <= maxIndex; i++)
    {
        if (tree[i] == '\0')
            printf("[%d] - ", i);
        else
        {
            printf("[%d] %c ", i, tree[i]);
            used++;
        }
    }

    printf("\n\nEnter index to check: ");
    scanf("%d", &index);

    if (index < 1 || index >= MAX)
    {
        printf("Invalid index.\n");
        return 0;
    }

    printf("\nArray Formula Results:\n");

    if (index == 1)
        printf("Parent: NULL\n");
    else if (index / 2 <= maxIndex && tree[index / 2] != '\0')
        printf("Parent: %c\n", tree[index / 2]);
    else
        printf("Parent: NULL\n");

    if (2 * index < MAX && tree[2 * index] != '\0')
        printf("Left Child: %c\n", tree[2 * index]);
    else
        printf("Left Child: NULL\n");

    if (2 * index + 1 < MAX && tree[2 * index + 1] != '\0')
        printf("Right Child: %c\n", tree[2 * index + 1]);
    else
        printf("Right Child: NULL\n");

    struct Node *node = getNode(root, index, 1);

    printf("\nPointer Verification:\n");

    if (node == NULL)
        printf("Node at index %d: NULL\n", index);
    else
    {
        printf("Node: %c\n", node->data);
        showNode("Left Child: ", node->left);
        showNode("Right Child: ", node->right);
    }

    printf("\nTotal cells used: %d\n", used);
    printf("Total cells required: %d\n", maxIndex);
    printf("Wasted cells: %d\n", maxIndex - used);

    return 0;
}