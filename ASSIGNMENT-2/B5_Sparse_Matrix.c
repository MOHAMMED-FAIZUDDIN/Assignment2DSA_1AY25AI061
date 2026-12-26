
#include <stdio.h>
#include <stdlib.h>

typedef struct MatrixNode *Node;

struct MatrixNode {
    int tag;

    union {
        struct {
            int row, col, value;
            Node right, down;
        } entry;

        struct {
            Node right, down;
        } head;
    } u;
};

Node *hd;
int rows, cols, terms, size;

Node getNode(void) {
    Node p = malloc(sizeof(struct MatrixNode));

    if (!p) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    return p;
}

void createMatrix(void) {
    int i, r, c, value;
    Node p, rowTail, colTail;

    size = (rows > cols) ? rows : cols;

    hd = malloc((size + 1) * sizeof(Node));

    if (!hd)
        exit(1);

    /* Create head nodes */
    for (i = 0; i < size; i++) {
        hd[i] = getNode();
        hd[i]->tag = 1;
        hd[i]->u.head.right = hd[i];
        hd[i]->u.head.down = hd[i];
    }

    /* Create master head node */
    hd[size] = getNode();
    hd[size]->tag = 1;
    hd[size]->u.head.right = hd[0];
    hd[size]->u.head.down = hd[0];

    /* Read and insert nonzero terms */
    for (i = 0; i < terms; i++) {
        printf("Enter row, column and value: ");
        scanf("%d%d%d", &r, &c, &value);

        if (r < 0 || r >= rows ||
            c < 0 || c >= cols || value == 0) {
            printf("Invalid entry! Enter again.\n");
            i--;
            continue;
        }

        p = getNode();
        p->tag = 0;

        p->u.entry.row = r;
        p->u.entry.col = c;
        p->u.entry.value = value;

        /* Insert into row list */
        rowTail = hd[r];

        while (rowTail->u.head.right != hd[r])
            rowTail = rowTail->u.head.right;

        p->u.entry.right = hd[r];
        rowTail->u.head.right = p;

        /* Insert into column list */
        colTail = hd[c];

        while (colTail->u.head.down != hd[c])
            colTail = colTail->u.head.down;

        p->u.entry.down = hd[c];
        colTail->u.head.down = p;
    }
}

void displayMatrix(void) {
    int r, c;
    Node p;

    printf("\nSparse Matrix:\n");

    for (r = 0; r < rows; r++) {
        p = hd[r]->u.head.right;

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

void columnSum(void) {
    int c, sum;
    Node p;

    printf("\nColumn Sums:\n");

    for (c = 0; c < cols; c++) {
        sum = 0;
        p = hd[c]->u.head.down;

        while (p != hd[c]) {
            sum += p->u.entry.value;
            p = p->u.entry.down;
        }

        printf("Column %d = %d\n", c, sum);
    }
}

void freeMatrix(void) {
    int i;
    Node p, temp;

    /* Free entry nodes through row lists */
    for (i = 0; i < rows; i++) {
        p = hd[i]->u.head.right;

        while (p != hd[i]) {
            temp = p;
            p = p->u.entry.right;
            free(temp);
        }
    }

    /* Free head nodes and master node */
    for (i = 0; i <= size; i++)
        free(hd[i]);

    free(hd);
}

int main(void) {
    int allocated;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);

    if (rows <= 0 || cols <= 0 ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid matrix dimensions!\n");
        return 1;
    }

    createMatrix();

    displayMatrix();

    columnSum();

    allocated = size + terms + 1;

    printf("\nTotal allocated nodes = %d\n", allocated);
    printf("Expected nodes = %d\n", size + terms + 1);

    freeMatrix();

    return 0;
}
