#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    int top;
    double items[MAX];
} Stack;

void push(Stack *s, double value) {
    if (s->top == (MAX - 1))
        printf("Stack Overflow\n");
    else
        s->items[++s->top] = value;
}

double pop(Stack *s) {
    if (s->top == -1) {
        printf("Stack Underflow\n");
        return -1;  
    } else
        return s->items[s->top--];
}

int isOperator(char symbol) {
    return symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/';
}

int precedence(char operator) {
    switch (operator) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

void infixToPostfix(char *infix, char *postfix) {
    Stack s;
    s.top = -1;
    int i = 0, j = 0;
    char token, t;

    while ((token = infix[i++]) != '\0') {
        if (token == ' ') continue;

        if (token == '(') {
            push(&s, token);
        } else if (isOperator(token)) {
            while (s.top != -1 && precedence(token) <= precedence(s.items[s.top]) && s.items[s.top] != '(') {
                postfix[j++] = pop(&s);
                postfix[j++] = ' ';
            }
            push(&s, token);
        } else if (token == ')') {
            while ((t = pop(&s)) != '(') {
                postfix[j++] = t;
                postfix[j++] = ' ';
            }
        } else if (isdigit(token) || token == '.') {
            postfix[j++] = token;
            while (isdigit(infix[i]) || infix[i] == '.') {
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' ';
        }
    }

    while (s.top != -1) {
        postfix[j++] = pop(&s);
        postfix[j++] = ' ';
    }

    postfix[j] = '\0';
}

double evaluatePostfix(char *postfix) {
    Stack s;
    s.top = -1;
    int i = 0;
    char token;
    double a, b;

    while ((token = postfix[i++]) != '\0') {
        if (token == ' ') continue;

        if (isOperator(token)) {
            b = pop(&s);
            a = pop(&s);
            switch (token) {
                case '+': push(&s, a + b); break;
                case '-': push(&s, a - b); break;
                case '*': push(&s, a * b); break;
                case '/': push(&s, a / b); break;
            }
        } else {
            double num = 0.0, factor = 1.0;
            if (token == '-') {
                factor = -1.0;
                token = postfix[i++];
            }
            while (isdigit(token) || token == '.') {
                if (token == '.') {
                    double decimal = 0.1;
                    while (isdigit(postfix[i])) {
                        num += (postfix[i++] - '0') * decimal;
                        decimal /= 10;
                    }
                } else {
                    num = num * 10.0 + (token - '0');
                    token = postfix[i++];
                }
            }
            push(&s, num * factor);
        }
    }

    return pop(&s);
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter an infix expression: ");
    fgets(infix, MAX, stdin);
    infix[strcspn(infix, "\n")] = 0;  

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);
    printf("Result: %.2f\n", evaluatePostfix(postfix));

    return 0;
}
