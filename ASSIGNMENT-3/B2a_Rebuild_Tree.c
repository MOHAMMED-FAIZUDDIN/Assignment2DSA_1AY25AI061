#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
    char data;
    struct Node *left, *right;
};

int preIndex = 0;

struct Node *buildTree(char pre[], char in[], int start, int end)
{
    if (start > end)
        return NULL;

    struct Node *root = malloc(sizeof(struct Node));
    root->data = pre[preIndex++];
    root->left = root->right = NULL;

    int i;
    for (i = start; i <= end; i++)
        if (in[i] == root->data)
            break;

    if (i > end)
    {
        free(root);
        return NULL;
    }

    root->left = buildTree(pre, in, start, i - 1);
    root->right = buildTree(pre, in, i + 1, end);

    return root;
}

void preorder(struct Node *root)
{
    if (root == NULL) return;

    printf("%c ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct Node *root)
{
    if (root == NULL) return;

    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

void postorder(struct Node *root)
{
    if (root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    printf("%c ", root->data);
}

int main()
{
    char pre[100], in[100];
    int i, j, n;

    printf("Enter preorder: ");
    scanf("%99s", pre);

    printf("Enter inorder: ");
    scanf("%99s", in);

    n = strlen(pre);

    if (n != strlen(in))
    {
        printf("Error: Inconsistent input.\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (pre[i] == pre[j] || in[i] == in[j])
            {
                printf("Error: Characters must be distinct.\n");
                return 0;
            }
        }

        if (strchr(in, pre[i]) == NULL)
        {
            printf("Error: Inconsistent input.\n");
            return 0;
        }
    }

    preIndex = 0;
    struct Node *root = buildTree(pre, in, 0, n - 1);

    if (preIndex != n)
    {
        printf("Error: Invalid traversals.\n");
        return 0;
    }

    printf("\nPostorder: ");
    postorder(root);

    printf("\nPreorder verification: ");
    preorder(root);

    printf("\nInorder verification: ");
    inorder(root);

    return 0;
}