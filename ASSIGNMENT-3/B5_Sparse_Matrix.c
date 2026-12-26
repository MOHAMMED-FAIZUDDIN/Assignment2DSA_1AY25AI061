#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct Node {
    int tag;

    union {
        struct {
            int row, col, value;
            struct Node *right, *down;
        } entry;

        struct Node *next;
    } u;

} Node;

Node *hd[MAX];
int rows, cols, terms, size;

Node* createNode() {
    Node *p = malloc(sizeof(Node));

    if (p == NULL) {
        printf("Memory allocation failed");
        exit(1);
    }

    return p;
}

/* Create sparse matrix */
void createMatrix() {
    int i, r, c, value;
    Node *p, *rowTail, *colTail;

    size = rows > cols ? rows : cols;

    for (i = 0; i < size; i++) {
        hd[i] = createNode();
        hd[i]->tag = 1;
        hd[i]->u.next = hd[i];
    }

    for (i = 0; i < terms; i++) {
        printf("Enter row, column, value: ");
        scanf("%d%d%d", &r, &c, &value);

        if (r < 0 || r >= rows ||
            c < 0 || c >= cols || value == 0) {
            printf("Invalid entry!\n");
            i--;
            continue;
        }

        p = createNode();
        p->tag = 0;
        p->u.entry.row = r;
        p->u.entry.col = c;
        p->u.entry.value = value;

        rowTail = hd[r];

        while (rowTail->u.next != hd[r])
            rowTail = rowTail->u.next;

        p->u.entry.right = hd[r];
        rowTail->u.next = p;

        colTail = hd[c];

        while (colTail->u.next != hd[c])
            colTail = colTail->u.next;

        p->u.entry.down = hd[c];
        colTail->u.next = p;
    }
}

/* Display matrix */
void displayMatrix() {
    int r, c;
    Node *p;

    printf("\nSparse Matrix:\n");

    for (r = 0; r < rows; r++) {
        p = hd[r]->u.next;

        for (c = 0; c < cols; c++) {
            if (p != hd[r] && p->u.entry.col == c) {
                printf("%4d", p->u.entry.value);
                p = p->u.entry.right;
            } else {
                printf("%4d", 0);
            }
        }

        printf("\n");
    }
}

/* Calculate column sums */
void columnSum() {
    int c, sum;
    Node *p;

    printf("\nColumn Sums:\n");

    for (c = 0; c < cols; c++) {
        sum = 0;
        p = hd[c]->u.next;

        while (p != hd[c]) {
            sum += p->u.entry.value;
            p = p->u.entry.down;
        }

        printf("Column %d = %d\n", c, sum);
    }
}

/* Free memory */
void freeMatrix() {
    int i;
    Node *p, *temp;

    for (i = 0; i < size; i++) {
        p = hd[i]->u.next;

        while (p != hd[i]) {
            temp = p;
            p = p->u.entry.right;
            free(temp);
        }

        free(hd[i]);
    }
}

int main() {
    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);

    if (rows <= 0 || cols <= 0 ||
        rows > MAX || cols > MAX ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid input!");
        return 1;
    }

    createMatrix();

    displayMatrix();
    columnSum();

    printf("\nTotal nodes = %d",
           (rows > cols ? rows : cols) + terms);

    printf("\nExpected nodes = %d\n",
           (rows > cols ? rows : cols) + terms);

    freeMatrix();

    return 0;
}