#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VERTICES 20

typedef struct node *node_pointer;
typedef struct node {
    int vertex;
    node_pointer link;
} node;

int adj_matrix[MAX_VERTICES][MAX_VERTICES];
node_pointer graph[MAX_VERTICES];
int n, e, directed;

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

void list_remove(int u, int v)
{
    node_pointer *p = &graph[u];
    while (*p && (*p)->vertex != v) p = &(*p)->link;
    if (*p) {
        node_pointer temp = *p;
        *p = temp->link;
        free(temp);
    }
}

int insert_edge(int u, int v)
{
    if (u < 0 || v < 0 || u >= n || v >= n) { printf("  (%d,%d) rejected: invalid vertex\n", u, v); return 0; }
    if (u == v) { printf("  (%d,%d) rejected: self-loop\n", u, v); return 0; }
    if (adj_matrix[u][v]) { printf("  (%d,%d) rejected: duplicate edge\n", u, v); return 0; }
    adj_matrix[u][v] = 1;
    list_add(u, v);
    if (!directed) {
        adj_matrix[v][u] = 1;
        list_add(v, u);
    }
    e++;
    return 1;
}

int delete_edge(int u, int v)
{
    if (u < 0 || v < 0 || u >= n || v >= n || !adj_matrix[u][v]) { printf("  (%d,%d) does not exist\n", u, v); return 0; }
    adj_matrix[u][v] = 0;
    list_remove(u, v);
    if (!directed) {
        adj_matrix[v][u] = 0;
        list_remove(v, u);
    }
    e--;
    return 1;
}

void adjacent(int v)
{
    printf("  Adjacent(%d): ", v);
    for (node_pointer p = graph[v]; p; p = p->link) printf("%d ", p->vertex);
    printf("\n");
}

int is_empty(void) { return e == 0; }

void show(void)
{
    printf("\nAdjacency matrix:\n     ");
    for (int j = 0; j < n; j++) printf("%3d", j);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("  %d: ", i);
        for (int j = 0; j < n; j++) printf("%3d", adj_matrix[i][j]);
        printf("\n");
    }
    printf("\nAdjacency lists:\n");
    for (int i = 0; i < n; i++) {
        printf("  [%d]", i);
        for (node_pointer p = graph[i]; p; p = p->link) printf(" -> %d", p->vertex);
        printf(" -> NULL\n");
    }

    int sum = 0;
    if (!directed) {
        printf("\nDegrees: ");
        for (int i = 0; i < n; i++) {
            int d = 0;
            for (int j = 0; j < n; j++) d += adj_matrix[i][j];
            printf("deg(%d)=%d  ", i, d);
            sum += d;
        }
        printf("\nCheck: e = (sum of degrees)/2 -> %d = %d/2 -> %s\n", e, sum, e == sum / 2 ? "TRUE" : "FALSE");
        printf("Memory: matrix = n^2 = %d cells, lists = n + 2e = %d + %d = %d nodes\n", n * n, n, 2 * e, n + 2 * e);
    } else {
        int sin = 0;
        printf("\nVertex  in-degree  out-degree\n");
        for (int i = 0; i < n; i++) {
            int in = 0, out = 0;
            for (int j = 0; j < n; j++) { out += adj_matrix[i][j]; in += adj_matrix[j][i]; }
            printf("  %d       %d          %d\n", i, in, out);
            sum += out; sin += in;
        }
        printf("Check: sum of in-degrees = sum of out-degrees = e -> %d = %d = %d -> %s\n", sin, sum, e,
               (sin == e && sum == e) ? "TRUE" : "FALSE");
        printf("Memory: matrix = n^2 = %d cells, lists = n + e = %d + %d = %d nodes\n", n * n, n, e, n + e);
    }
    printf("For a sparse graph the adjacency lists use less memory.\n");
}

void free_graph(void)
{
    for (int i = 0; i < n; i++) {
        while (graph[i]) {
            node_pointer t = graph[i];
            graph[i] = t->link;
            free(t);
        }
        for (int j = 0; j < n; j++) adj_matrix[i][j] = 0;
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
        int edges = read_int();
        printf("\n");
        int eu[100], ev[100];
        for (int i = 0; i < edges; i++) {
            printf("Edge %d (u v): ", i + 1);
            eu[i] = read_int();
            ev[i] = read_int();
            printf("\n");
        }
        printf("Undirected (0) or directed (1): ");
        directed = read_int();
        printf("\n");
        printf("Graph is %s. IsEmpty = %s\n", directed ? "DIRECTED" : "UNDIRECTED", "TRUE");

        e = 0;
        for (int i = 0; i < edges; i++) insert_edge(eu[i], ev[i]);
        printf("Edges accepted = %d, IsEmpty = %s\n", e, is_empty() ? "TRUE" : "FALSE");
        show();

        char op;
        int u, v;
        while (1) {
            printf("\nOperation (i u v / d u v / a v / x = done): ");
            if (scanf(" %c", &op) != 1) break;
            if (op == 'x') { if (!isatty(0)) printf("x\n"); break; }
            if (op == 'a') {
                scanf("%d", &v);
                if (!isatty(0)) printf("a %d\n", v);
                adjacent(v);
            } else {
                scanf("%d %d", &u, &v);
                if (!isatty(0)) printf("%c %d %d\n", op, u, v);
                if (op == 'i' && insert_edge(u, v)) printf("  InsertEdge(%d,%d) done, e = %d\n", u, v, e);
                if (op == 'd' && delete_edge(u, v)) printf("  DeleteEdge(%d,%d) done, e = %d\n", u, v, e);
                adjacent(u);
            }
        }
        free_graph();
    }
    return 0;
}
