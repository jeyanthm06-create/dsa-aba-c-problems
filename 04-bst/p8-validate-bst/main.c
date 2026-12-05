#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(int key)
{
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = key;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* Builds a tree from preorder input; -1 means "no child" */
struct Node *buildTree(void)
{
    int key;
    struct Node *node;

    if (scanf("%d", &key) != 1 || key == -1)
        return NULL;
    node = createNode(key);
    node->left = buildTree();
    node->right = buildTree();
    return node;
}

/* Every node must lie strictly between lo and hi (not just match its parent) */
int isBST(struct Node *root, long long lo, long long hi, int *bad)
{
    if (root == NULL)
        return 1;
    if (root->data <= lo || root->data >= hi)
    {
        *bad = root->data;
        return 0;
    }
    if (!isBST(root->left, lo, root->data, bad))
        return 0;
    return isBST(root->right, root->data, hi, bad);
}

void inorder(struct Node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeTree(struct Node *root)
{
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main()
{
    struct Node *root;
    int bad = 0;

    printf("Enter tree in preorder (-1 for no child): ");
    root = buildTree();

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return 0;
    }

    printf("Inorder: ");
    inorder(root);
    printf("\n");

    if (isBST(root, LLONG_MIN, LLONG_MAX, &bad))
        printf("Valid BST\n");
    else
        printf("Not a valid BST: key %d violates the allowed range\n", bad);

    freeTree(root);
    return 0;
}