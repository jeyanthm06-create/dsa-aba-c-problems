#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Node
{
    char data;
    struct Node *left;
    struct Node *right;
};

struct Node *stack[MAX];
int top = -1;

struct Node *createNode(char data)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void freeTree(struct Node *root)
{
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void push(struct Node *n)
{
    if (top == MAX - 1)
    {
        printf("Stack overflow\n");
        exit(1);
    }
    stack[++top] = n;
}

struct Node *pop(void)
{
    if (top == -1)
        return NULL;
    return stack[top--];
}

void clearStack(void)
{
    while (top != -1)
        freeTree(pop());
}

int isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* Builds an expression tree from a postfix string (single-digit operands) */
struct Node *buildTree(const char *postfix)
{
    int i;
    char c;
    struct Node *l, *r, *node;

    for (i = 0; postfix[i] != '\0'; i++)
    {
        c = postfix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isdigit((unsigned char)c))
        {
            push(createNode(c));
        }
        else if (isOperator(c))
        {
            r = pop();
            l = pop();
            if (l == NULL || r == NULL)
            {
                freeTree(l);
                freeTree(r);
                clearStack();
                return NULL;
            }
            node = createNode(c);
            node->left = l;
            node->right = r;
            push(node);
        }
        else
        {
            clearStack();
            return NULL;
        }
    }

    if (top != 0)
    {
        clearStack();
        return NULL;
    }
    return pop();
}

void inorder(struct Node *root)
{
    if (root == NULL)
        return;
    if (root->left != NULL)
        printf("(");
    inorder(root->left);
    printf("%c", root->data);
    inorder(root->right);
    if (root->right != NULL)
        printf(")");
}

void preorder(struct Node *root)
{
    if (root == NULL)
        return;
    printf("%c", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root)
{
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%c", root->data);
}

int power(int base, int exp)
{
    int result = 1;
    while (exp-- > 0)
        result *= base;
    return result;
}

int evaluate(struct Node *root, int *error)
{
    int a, b;

    if (root->left == NULL && root->right == NULL)
        return root->data - '0';

    a = evaluate(root->left, error);
    b = evaluate(root->right, error);

    switch (root->data)
    {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        if (b == 0)
        {
            *error = 1;
            return 0;
        }
        return a / b;
    case '^':
        if (b < 0)
        {
            *error = 1;
            return 0;
        }
        return power(a, b);
    }
    return 0;
}

int main(void)
{
    char postfix[MAX];
    struct Node *root;
    int error = 0, value;

    printf("Enter postfix expression (single-digit operands): ");
    if (fgets(postfix, sizeof(postfix), stdin) == NULL)
        return 1;
    postfix[strcspn(postfix, "\n")] = '\0';

    root = buildTree(postfix);
    if (root == NULL)
    {
        printf("Invalid postfix expression\n");
        return 0;
    }

    printf("Inorder (infix)     : ");
    inorder(root);
    printf("\nPreorder (prefix)   : ");
    preorder(root);
    printf("\nPostorder (postfix) : ");
    postorder(root);
    printf("\n");

    value = evaluate(root, &error);
    if (error)
        printf("Error: division by zero or negative exponent\n");
    else
        printf("Value               : %d\n", value);

    freeTree(root);
    return 0;
}