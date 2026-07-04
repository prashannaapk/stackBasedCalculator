#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int top;
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->data[++s->top] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

int tokenize(char *expr, char *tokens[]) {
    int count = 0;
    char *token = strtok(expr, " ");

    while (token != NULL) {
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }

    return count;
}

int evaluate(char *tokens[], int n, int isPrefix) {
    Stack s;
    init(&s);

    int i = isPrefix ? n - 1 : 0;
    int step = isPrefix ? -1 : 1;

    while (i >= 0 && i < n) {
        char *token = tokens[i];

        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
            push(&s, atoi(token));
        }
        else if (strlen(token) == 1 && strchr("+-*/", token[0])) {
            if (s.top < 1) {
                printf("Invalid expression (not enough operands)\n");
                exit(1);
            }

            int b = pop(&s);
            int a = pop(&s);
            int result;

            switch (token[0]) {
                case '+':
                    result = isPrefix ? a + b : b + a;
                    break;

                case '-':
                    result = isPrefix ? a - b : b - a;
                    break;

                case '*':
                    result = isPrefix ? a * b : b * a;
                    break;

                case '/':
                    if ((isPrefix && b == 0) || (!isPrefix && a == 0)) {
                        printf("Division by zero error\n");
                        exit(1);
                    }
                    result = isPrefix ? a / b : b / a;
                    break;

                default:
                    printf("Invalid operator\n");
                    exit(1);
            }

            push(&s, result);
        }
        else {
            printf("Invalid token: %s\n", token);
            exit(1);
        }

        i += step;
    }

    if (s.top != 0) {
        printf("Invalid expression (stack not reduced to single result)\n");
        exit(1);
    }

    return pop(&s);
}

int main() {
    char input[256], mode;
    char *tokens[MAX];
    int n;

    printf("Enter expression (tokens separated by space): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    printf("Prefix or Postfix? (p/x): ");
    scanf(" %c", &mode);

    n = tokenize(input, tokens);

    int result = evaluate(tokens, n, mode == 'p');

    printf("Result: %d\n", result);

    return 0;
}

