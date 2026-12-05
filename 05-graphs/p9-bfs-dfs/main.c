#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct AdjNode
{
    int vertex;
    struct AdjNode *next;
};

struct AdjNode *adj[MAX];
int visited[MAX];

/* Appends v at the END of u's list so neighbours stay in input order */
void append(int u, int v)
{
    struct AdjNode *n = (struct AdjNode *)malloc(sizeof(struct AdjNode));
    struct AdjNode *t;

    n->vertex = v;
    n->next = NULL;
    if (adj[u] == NULL)
    {
        adj[u] = n;
    }
    else
    {
        t = adj[u];
        while (t->next != NULL)
            t = t->next;
        t->next = n;
    }
}

/* Undirected edge: add both directions */
void addEdge(int u, int v)
{
    append(u, v);
    if (u != v)
        append(v, u);
}

void resetVisited(int V)
{
    int i;
    for (i = 0; i < V; i++)
        visited[i] = 0;
}

void bfs(int start)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int u;
    struct AdjNode *p;

    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear)
    {
        u = queue[front++];
        printf("%d ", u);
        for (p = adj[u]; p != NULL; p = p->next)
        {
            if (!visited[p->vertex])
            {
                visited[p->vertex] = 1;
                queue[rear++] = p->vertex;
            }
        }
    }
}

void dfs(int u)
{
    struct AdjNode *p;

    visited[u] = 1;
    printf("%d ", u);
    for (p = adj[u]; p != NULL; p = p->next)
    {
        if (!visited[p->vertex])
            dfs(p->vertex);
    }
}

void printGraph(int V)
{
    int i;
    struct AdjNode *p;

    printf("Adjacency list:\n");
    for (i = 0; i < V; i++)
    {
        printf("%d:", i);
        for (p = adj[i]; p != NULL; p = p->next)
            printf(" %d", p->vertex);
        printf("\n");
    }
}

void freeGraph(int V)
{
    int i;
    struct AdjNode *p, *next;

    for (i = 0; i < V; i++)
    {
        p = adj[i];
        while (p != NULL)
        {
            next = p->next;
            free(p);
            p = next;
        }
        adj[i] = NULL;
    }
}

int main()
{
    int V, E, i, u, v, start, missing;

    printf("Enter number of vertices (1 to %d): ", MAX);
    scanf("%d", &V);
    if (V < 1 || V > MAX)
    {
        printf("Invalid number of vertices\n");
        return 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &E);
    if (E < 0)
        E = 0;

    if (E > 0)
        printf("Enter %d edges (u v), vertices are 0 to %d: ", E, V - 1);
    for (i = 0; i < E; i++)
    {
        scanf("%d %d", &u, &v);
        if (u < 0 || u >= V || v < 0 || v >= V)
        {
            printf("Invalid edge %d %d ignored\n", u, v);
            continue;
        }
        addEdge(u, v);
    }

    printf("Enter start vertex: ");
    scanf("%d", &start);
    if (start < 0 || start >= V)
    {
        printf("Invalid start vertex\n");
        freeGraph(V);
        return 0;
    }

    printGraph(V);

    resetVisited(V);
    printf("BFS: ");
    bfs(start);
    printf("\n");

    resetVisited(V);
    printf("DFS: ");
    dfs(start);
    printf("\n");

    missing = 0;
    for (i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            if (!missing)
                printf("Not reachable from %d:", start);
            printf(" %d", i);
            missing = 1;
        }
    }
    if (missing)
        printf("\n");

    freeGraph(V);
    return 0;
}