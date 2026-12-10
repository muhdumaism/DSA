#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VERTICES 20
#define MIN2(x, y) ((x) < (y) ? (x) : (y))

typedef struct node *node_pointer;
typedef struct node {
    int vertex;
    node_pointer link;
} node;

node_pointer graph[MAX_VERTICES];
int visited[MAX_VERTICES];
int dfn[MAX_VERTICES], low[MAX_VERTICES], is_ap[MAX_VERTICES];
int n, num, tree_edges;

int read_int(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d ", x);
    return x;
}

void list_add(int u, int v)
{
    node_pointer temp = malloc(sizeof(node)), *p = &graph[u];
    temp->vertex = v;
    while (*p && (*p)->vertex < v) p = &(*p)->link;
    temp->link = *p;
    *p = temp;
}

void dfs(int v)
{
    visited[v] = 1;
    printf("%d ", v);
    for (node_pointer w = graph[v]; w; w = w->link)
        if (!visited[w->vertex]) dfs(w->vertex);
}

void bfs(int v)
{
    int queue[MAX_VERTICES], front = 0, rear = 0;
    visited[v] = 1;
    printf("%d ", v);
    queue[rear++] = v;
    while (front < rear) {
        v = queue[front++];
        for (node_pointer w = graph[v]; w; w = w->link)
            if (!visited[w->vertex]) {
                printf("%d ", w->vertex);
                visited[w->vertex] = 1;
                queue[rear++] = w->vertex;
            }
    }
}

void reset(void) { for (int i = 0; i < n; i++) visited[i] = 0; }

int connected(void)
{
    int comps = 0;
    reset();
    for (int i = 0; i < n; i++)
        if (!visited[i]) {
            printf("  Component %d: ", ++comps);
            dfs(i);
            printf("\n");
        }
    return comps;
}

void dfs_tree(int v)
{
    visited[v] = 1;
    for (node_pointer w = graph[v]; w; w = w->link)
        if (!visited[w->vertex]) {
            printf("(%d,%d) ", v, w->vertex);
            tree_edges++;
            dfs_tree(w->vertex);
        }
}

void bfs_tree(int v)
{
    int queue[MAX_VERTICES], front = 0, rear = 0;
    visited[v] = 1;
    queue[rear++] = v;
    while (front < rear) {
        v = queue[front++];
        for (node_pointer w = graph[v]; w; w = w->link)
            if (!visited[w->vertex]) {
                printf("(%d,%d) ", v, w->vertex);
                tree_edges++;
                visited[w->vertex] = 1;
                queue[rear++] = w->vertex;
            }
    }
}

void dfnlow(int u, int v)
{
    int children = 0;
    dfn[u] = low[u] = num++;
    for (node_pointer ptr = graph[u]; ptr; ptr = ptr->link) {
        int w = ptr->vertex;
        if (dfn[w] < 0) {
            children++;
            dfnlow(w, u);
            low[u] = MIN2(low[u], low[w]);
            if (v != -1 && low[w] >= dfn[u]) is_ap[u] = 1;
        } else if (w != v)
            low[u] = MIN2(low[u], dfn[w]);
    }
    if (v == -1 && children > 1) is_ap[u] = 1;
}

void free_graph(void)
{
    for (int i = 0; i < n; i++)
        while (graph[i]) {
            node_pointer t = graph[i];
            graph[i] = t->link;
            free(t);
        }
}

int main(void)
{
    int test = 1;
    while (1) {
        int c;
        while ((c = getchar()) == ' ' || c == '\n') ;
        if (c == EOF) break;
        ungetc(c, stdin);

        printf("\n========== Test %d ==========\n", test++);
        printf("Enter n e: ");
        n = read_int();
        int e = read_int();
        printf("\nEnter %d edges (u v): ", e);
        for (int i = 0; i < e; i++) {
            int u = read_int(), v = read_int();
            list_add(u, v);
            list_add(v, u);
        }
        printf("\n\nAdjacency lists:\n");
        for (int i = 0; i < n; i++) {
            printf("  [%d]", i);
            for (node_pointer p = graph[i]; p; p = p->link) printf(" -> %d", p->vertex);
            printf("\n");
        }

        reset(); printf("\nDFS from 0: "); dfs(0); printf("\n");
        reset(); printf("BFS from 0: "); bfs(0); printf("\n");

        printf("\nConnected components:\n");
        int comps = connected();
        printf("  Number of components = %d (%s)\n", comps, comps == 1 ? "connected" : "not connected");

        reset(); tree_edges = 0;
        printf("\nDFS spanning %s edges: ", comps == 1 ? "tree" : "forest");
        for (int i = 0; i < n; i++) if (!visited[i]) dfs_tree(i);
        printf("\n  Edges = %d, expected n - components = %d - %d = %d -> %s\n", tree_edges, n, comps, n - comps,
               tree_edges == n - comps ? "OK" : "WRONG");

        reset(); tree_edges = 0;
        printf("BFS spanning %s edges: ", comps == 1 ? "tree" : "forest");
        for (int i = 0; i < n; i++) if (!visited[i]) bfs_tree(i);
        printf("\n  Edges = %d, expected n - components = %d - %d = %d -> %s\n", tree_edges, n, comps, n - comps,
               tree_edges == n - comps ? "OK" : "WRONG");

        for (int i = 0; i < n; i++) { dfn[i] = low[i] = -1; is_ap[i] = 0; }
        num = 0;
        for (int i = 0; i < n; i++) if (dfn[i] < 0) dfnlow(i, -1);
        printf("\nBonus - dfn and low values:\n  vertex: ");
        for (int i = 0; i < n; i++) printf("%3d", i);
        printf("\n  dfn   : ");
        for (int i = 0; i < n; i++) printf("%3d", dfn[i]);
        printf("\n  low   : ");
        for (int i = 0; i < n; i++) printf("%3d", low[i]);
        printf("\n  Articulation points: ");
        int any = 0;
        for (int i = 0; i < n; i++) if (is_ap[i]) { printf("%d ", i); any = 1; }
        printf("%s\n", any ? "" : "none");
        free_graph();
    }
    return 0;
}
