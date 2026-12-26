/*
 * B1 - Expression Evaluator
 * Supports single-digit operands and +, -, *, /, %, and parentheses.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char *data;
    int top;
    int capacity;
} CharStack;

void initStack(CharStack *s) {
    s->capacity = 4;
    s->top = -1;
    s->data = malloc(s->capacity * sizeof(char));
}

int push(CharStack *s, char item) {
    if (s->top == s->capacity - 1) {
        int oldSize = s->capacity;
        int newSize = oldSize * 2;
        char *temp = realloc(s->data, newSize * sizeof(char));

        if (temp == NULL)
            return 0;

        s->data = temp;
        s->capacity = newSize;
        printf("Stack grew from %d to %d\n", oldSize, newSize);
    }

    s->data[++s->top] = item;
    return 1;
}

char pop(CharStack *s) {
    return s->data[s->top--];
}

char peek(CharStack *s) {
    return s->data[s->top];
}

void showStack(CharStack *s) {
    int i;

    printf("Stack: ");
    if (s->top == -1)
        printf("Empty");

    for (i = 0; i <= s->top; i++)
        printf("%c ", s->data[i]);

    printf("\n");
}

int isp(char op) {
    if (op == '(') return 0;
    if (op == '+' || op == '-') return 2;
    if (op == '*' || op == '/' || op == '%') return 4;
    return -1;
}

int icp(char op) {
    if (op == '(') return 5;
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 3;
    return -1;
}

int toPostfix(char infix[], char postfix[]) {
    CharStack s;
    int i, j = 0, balance = 0;

    initStack(&s);
    if (s.data == NULL)
        return 0;

    printf("\n--- Infix to Postfix ---\n");

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch)) {
            postfix[j++] = ch;
            postfix[j++] = ' ';
        } else if (ch == '(') {
            balance++;
            if (!push(&s, ch)) {
                free(s.data);
                return 0;
            }
        } else if (ch == ')') {
            if (balance == 0) {
                free(s.data);
                return -1;
            }

            while (s.top != -1 && peek(&s) != '(') {
                postfix[j++] = pop(&s);
                postfix[j++] = ' ';
            }
            pop(&s);
            balance--;
        } else if (isp(ch) != -1) {
            while (s.top != -1 && peek(&s) != '(' &&
                   isp(peek(&s)) >= icp(ch)) {
                postfix[j++] = pop(&s);
                postfix[j++] = ' ';
            }

            if (!push(&s, ch)) {
                free(s.data);
                return 0;
            }
        } else {
            free(s.data);
            return -1;
        }

        printf("Read '%c' -> ", ch);
        showStack(&s);
    }

    if (balance != 0) {
        free(s.data);
        return -1;
    }

    while (s.top != -1) {
        postfix[j++] = pop(&s);
        postfix[j++] = ' ';
    }

    postfix[j] = '\0';
    showStack(&s);
    free(s.data);
    return 1;
}

int evaluate(char postfix[], int *answer) {
    int stack[100], top = -1;
    int i;

    printf("\n--- Postfix Evaluation ---\n");

    for (i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch)) {
            stack[++top] = ch - '0';
        } else {
            int a, b, result;

            if (top < 1)
                return 0;

            b = stack[top--];
            a = stack[top--];

            switch (ch) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) return 0;
                    result = a / b;
                    break;
                case '%':
                    if (b == 0) return 0;
                    result = a % b;
                    break;
                default: return 0;
            }

            stack[++top] = result;
        }

        printf("Read '%c' -> Stack: ", ch);
        if (top == -1)
            printf("Empty");
        for (int k = 0; k <= top; k++)
            printf("%d ", stack[k]);
        printf("\n");
    }

    if (top != 0)
        return 0;

    *answer = stack[top];
    return 1;
}

int main(void) {
    char infix[100], postfix[300];
    int result, status;

    printf("Enter infix expression: ");
    if (fgets(infix, sizeof(infix), stdin) == NULL)
        return 1;

    status = toPostfix(infix, postfix);

    if (status == -1) {
        printf("Invalid expression or unbalanced parentheses.\n");
        return 1;
    }

    if (status == 0) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("\nPostfix: %s\n", postfix);

    if (!evaluate(postfix, &result)) {
        printf("Cannot evaluate the expression.\n");
        return 1;
    }

    printf("\nResult = %d\n", result);
    return 0;
}
