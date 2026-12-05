#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    if (top == MAX - 1)
    {
        printf("Stack overflow\n");
        return;
    }
    stack[++top] = c;
}

char pop(void)
{
    if (top == -1)
        return '\0';
    return stack[top--];
}

char peek(void)
{
    if (top == -1)
        return '\0';
    return stack[top];
}

int precedence(char op)
{
    switch (op)
    {
    case '^':
        return 3;
    case '*':
    case '/':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0;
    }
}

void infixToPostfix(const char *infix, char *postfix)
{
    int i, k = 0;
    char c, t;

    for (i = 0; infix[i] != '\0'; i++)
    {
        c = infix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isalnum((unsigned char)c))
        {
            postfix[k++] = c;
        }
        else if (c == '(')
        {
            push(c);
        }
        else if (c == ')')
        {
            while (top != -1 && peek() != '(')
                postfix[k++] = pop();
            pop(); /* discard '(' */
        }
        else
        {
            /* '^' is right-associative: pop only strictly higher precedence */
            while (top != -1 && peek() != '(' &&
                   (precedence(peek()) > precedence(c) ||
                    (precedence(peek()) == precedence(c) && c != '^')))
                postfix[k++] = pop();
            push(c);
        }
    }

    while (top != -1)
    {
        t = pop();
        if (t != '(')
            postfix[k++] = t;
    }
    postfix[k] = '\0';
}

int main(void)
{
    char infix[MAX], postfix[MAX];

    printf("Enter infix expression: ");
    if (fgets(infix, sizeof(infix), stdin) == NULL)
        return 1;
    infix[strcspn(infix, "\n")] = '\0';

    infixToPostfix(infix, postfix);
    printf("Postfix: %s\n", postfix);
    return 0;
}