#include <stdio.h>
#include <stdlib.h>

/* Right-threaded binary search tree.
   rthread == 1 : 'right' is a thread to the inorder successor (NULL for the last node)
   rthread == 0 : 'right' is a normal right child                                  */
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
    int rthread;
};

struct Node *createNode(int data)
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
    node->rthread = 1;
    return node;
}

struct Node *leftmost(struct Node *n)
{
    if (n == NULL)
        return NULL;
    while (n->left != NULL)
        n = n->left;
    return n;
}

struct Node *insert(struct Node *root, int key)
{
    struct Node *ptr = root;
    struct Node *par = NULL;
    struct Node *tmp;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Duplicate key %d ignored\n", key);
            return root;
        }
        par = ptr;
        if (key < ptr->data)
        {
            ptr = ptr->left;
        }
        else if (ptr->rthread == 0)
        {
            ptr = ptr->right;
        }
        else
        {
            break; /* right of par is a thread, so the new node goes here */
        }
    }

    tmp = createNode(key);

    if (par == NULL)
    {
        return tmp; /* first node: left NULL, right NULL, rthread 1 */
    }

    if (key < par->data)
    {
        tmp->right = par; /* successor of a new left child is its parent */
        tmp->rthread = 1;
        par->left = tmp;
    }
    else
    {
        tmp->right = par->right; /* new node inherits par's old successor */
        tmp->rthread = 1;
        par->right = tmp;
        par->rthread = 0;
    }
    return root;
}

/* Inorder traversal with no recursion and no stack: uses the threads */
void inorder(struct Node *root)
{
    struct Node *cur = leftmost(root);

    while (cur != NULL)
    {
        printf("%d ", cur->data);
        if (cur->rthread)
            cur = cur->right;
        else
            cur = leftmost(cur->right);
    }
}

void freeTree(struct Node *root)
{
    struct Node *cur = leftmost(root);
    struct Node *next;

    while (cur != NULL)
    {
        if (cur->rthread)
            next = cur->right;
        else
            next = leftmost(cur->right);
        free(cur);
        cur = next;
    }
}

int main(void)
{
    struct Node *root = NULL;
    int n, i, key;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid input\n");
        return 1;
    }

    if (n > 0)
        printf("Enter %d keys: ", n);
    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &key) != 1)
        {
            printf("Invalid input\n");
            freeTree(root);
            return 1;
        }
        root = insert(root, key);
    }

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return 0;
    }

    printf("Inorder (using threads): ");
    inorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}