#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct AdjNode
{
    int vertex;
    struct AdjNode *next;
};

struct AdjNode *adj[MAX];
int dist[MAX];
int parent[MAX];

/* Appends v at the END of u's list so neighbours stay in input order */
void append(int u, int v)
{
    struct AdjNode *n = (struct AdjNode *)malloc(sizeof(struct AdjNode));
    struct AdjNode *t;

    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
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

/* BFS from src. dist[v] = number of edges on a shortest path (-1 if unreachable),
   parent[v] = vertex before v on that path.                                    */
void bfs(int V, int src)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int i, u;
    struct AdjNode *p;

    for (i = 0; i < V; i++)
    {
        dist[i] = -1;
        parent[i] = -1;
    }

    dist[src] = 0;
    queue[rear++] = src;
    while (front < rear)
    {
        u = queue[front++];
        for (p = adj[u]; p != NULL; p = p->next)
        {
            if (dist[p->vertex] == -1)
            {
                dist[p->vertex] = dist[u] + 1;
                parent[p->vertex] = u;
                queue[rear++] = p->vertex;
            }
        }
    }
}

/* Prints the path by walking the parent links back to the source */
void printPath(int v)
{
    if (parent[v] != -1)
    {
        printPath(parent[v]);
        printf(" -> ");
    }
    printf("%d", v);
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

int main(void)
{
    int V, E, i, u, v, src, dest;

    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &V) != 1 || V < 1 || V > MAX)
    {
        printf("Invalid number of vertices\n");
        return 0;
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &E) != 1 || E < 0)
        E = 0;

    if (E > 0)
        printf("Enter %d edges (u v), vertices are 0 to %d: ", E, V - 1);
    for (i = 0; i < E; i++)
    {
        if (scanf("%d %d", &u, &v) != 2)
        {
            printf("Invalid input\n");
            freeGraph(V);
            return 0;
        }
        if (u < 0 || u >= V || v < 0 || v >= V)
        {
            printf("Invalid edge %d %d ignored\n", u, v);
            continue;
        }
        addEdge(u, v);
    }

    printf("Enter source vertex: ");
    if (scanf("%d", &src) != 1 || src < 0 || src >= V)
    {
        printf("Invalid source vertex\n");
        freeGraph(V);
        return 0;
    }

    printf("Enter destination vertex: ");
    if (scanf("%d", &dest) != 1 || dest < 0 || dest >= V)
    {
        printf("Invalid destination vertex\n");
        freeGraph(V);
        return 0;
    }

    bfs(V, src);

    printf("Distance from %d:\n", src);
    for (i = 0; i < V; i++)
    {
        if (dist[i] == -1)
            printf("%d: unreachable\n", i);
        else
            printf("%d: %d\n", i, dist[i]);
    }

    if (dist[dest] == -1)
    {
        printf("No path from %d to %d\n", src, dest);
    }
    else
    {
        printf("Shortest path from %d to %d: ", src, dest);
        printPath(dest);
        printf(" (length %d)\n", dist[dest]);
    }

    freeGraph(V);
    return 0;
}