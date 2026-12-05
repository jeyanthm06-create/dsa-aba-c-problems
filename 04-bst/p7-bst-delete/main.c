#include <stdio.h>
#include <stdlib.h>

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

struct Node *insert(struct Node *root, int key)
{
    if (root == NULL)
        return createNode(key);
    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    else
        printf("Duplicate key %d ignored\n", key);
    return root;
}

struct Node *search(struct Node *root, int key)
{
    while (root != NULL && root->data != key)
    {
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return root;
}

struct Node *findMin(struct Node *root)
{
    while (root->left != NULL)
        root = root->left;
    return root;
}

struct Node *deleteNode(struct Node *root, int key)
{
    struct Node *temp;
    struct Node *succ;

    if (root == NULL)
        return NULL;

    if (key < root->data)
    {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data)
    {
        root->right = deleteNode(root->right, key);
    }
    else
    {
        if (root->left == NULL)
        {
            /* Case 1 (leaf) and Case 2 (only right child) */
            temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL)
        {
            /* Case 2 (only left child) */
            temp = root->left;
            free(root);
            return temp;
        }
        /* Case 3: two children, replace with inorder successor */
        succ = findMin(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

const char *caseName(struct Node *n)
{
    if (n->left == NULL && n->right == NULL)
        return "leaf";
    if (n->left == NULL || n->right == NULL)
        return "one child";
    return "two children";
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
    struct Node *root = NULL;
    struct Node *target;
    int n, q, i, key;

    printf("Enter number of nodes: ");
    scanf("%d", &n);
    if (n <= 0)
    {
        printf("Tree is empty\n");
        return 0;
    }

    printf("Enter %d keys: ", n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &key);
        root = insert(root, key);
    }

    printf("Inorder: ");
    inorder(root);
    printf("\n");

    printf("Enter number of deletions: ");
    scanf("%d", &q);
    printf("Enter %d keys to delete: ", q);
    for (i = 0; i < q; i++)
    {
        scanf("%d", &key);
        target = search(root, key);
        if (target == NULL)
        {
            printf("Key %d not found\n", key);
            continue;
        }
        printf("Deleting %d (%s)\n", key, caseName(target));
        root = deleteNode(root, key);
        if (root == NULL)
        {
            printf("Tree is empty\n");
        }
        else
        {
            printf("Inorder: ");
            inorder(root);
            printf("\n");
        }
    }

    freeTree(root);
    return 0;
}