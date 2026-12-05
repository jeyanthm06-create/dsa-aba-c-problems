#include <stdio.h>
#include <stdlib.h>

/* Right-threaded binary search tree (same structure as P5).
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
            break;
        }
    }

    tmp = createNode(key);

    if (par == NULL)
        return tmp;

    if (key < par->data)
    {
        tmp->right = par;
        tmp->rthread = 1;
        par->left = tmp;
    }
    else
    {
        tmp->right = par->right;
        tmp->rthread = 1;
        par->right = tmp;
        par->rthread = 0;
    }
    return root;
}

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

/* Searches for key. While walking down, remembers the last node at which
   the search moved RIGHT: that node is the predecessor if the key's node
   has no left child. Returns NULL if the key is not present.            */
struct Node *search(struct Node *root, int key, struct Node **lastRight)
{
    struct Node *ptr = root;
    *lastRight = NULL;

    while (ptr != NULL)
    {
        if (key == ptr->data)
            return ptr;
        if (key < ptr->data)
        {
            ptr = ptr->left;
        }
        else
        {
            *lastRight = ptr;
            if (ptr->rthread)
                return NULL; /* right is a thread, so there is no right subtree */
            ptr = ptr->right;
        }
    }
    return NULL;
}

/* Successor: follow the thread, or take the leftmost node of the right subtree */
struct Node *successor(struct Node *node)
{
    if (node->rthread)
        return node->right; /* thread (NULL for the largest key) */
    return leftmost(node->right);
}

/* Predecessor: rightmost node of the left subtree if there is one,
   otherwise the last ancestor at which the search went right          */
struct Node *predecessor(struct Node *node, struct Node *lastRight)
{
    struct Node *p;

    if (node->left != NULL)
    {
        p = node->left;
        while (p->rthread == 0)
            p = p->right;
        return p;
    }
    return lastRight;
}

int main(void)
{
    struct Node *root = NULL;
    struct Node *found, *lastRight, *succ, *pred;
    int n, q, i, key;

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

    printf("Enter number of queries: ");
    if (scanf("%d", &q) != 1 || q < 0)
    {
        printf("Invalid input\n");
        freeTree(root);
        return 1;
    }

    if (q > 0)
        printf("Enter %d keys to search: ", q);
    for (i = 0; i < q; i++)
    {
        if (scanf("%d", &key) != 1)
        {
            printf("Invalid input\n");
            break;
        }

        found = search(root, key, &lastRight);
        if (found == NULL)
        {
            printf("Key %d not found\n", key);
            continue;
        }

        succ = successor(found);
        pred = predecessor(found, lastRight);

        printf("Key %d: successor = ", key);
        if (succ != NULL)
            printf("%d", succ->data);
        else
            printf("none");
        printf(", predecessor = ");
        if (pred != NULL)
            printf("%d", pred->data);
        else
            printf("none");
        printf("\n");
    }

    freeTree(root);
    return 0;
}