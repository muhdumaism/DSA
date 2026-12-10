#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX 100
#define TRUE 1
#define FALSE 0

typedef struct threaded_tree *threaded_pointer;
typedef struct threaded_tree {
    short int left_thread;
    threaded_pointer left_child;
    char data;
    threaded_pointer right_child;
    short int right_thread;
} threaded_tree;

threaded_pointer head;
threaded_pointer order[MAX];
int n_order;

threaded_pointer new_node(char data)
{
    threaded_pointer temp = malloc(sizeof(threaded_tree));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = data;
    temp->left_child = temp->right_child = NULL;
    temp->left_thread = temp->right_thread = FALSE;
    return temp;
}

threaded_pointer build_level_order(char tokens[], int count)
{
    threaded_pointer queue[MAX];
    int front = 0, rear = 0, i = 0;

    if (count == 0 || tokens[0] == '#') return NULL;
    threaded_pointer root = new_node(tokens[i++]);
    queue[rear++] = root;
    while (front < rear && i < count) {
        threaded_pointer cur = queue[front++];
        if (i < count) { if (tokens[i] != '#') queue[rear++] = cur->left_child = new_node(tokens[i]); i++; }
        if (i < count) { if (tokens[i] != '#') queue[rear++] = cur->right_child = new_node(tokens[i]); i++; }
    }
    return root;
}

int count_null(threaded_pointer p)
{
    if (!p) return 1;
    return count_null(p->left_child) + count_null(p->right_child);
}

void collect(threaded_pointer p)
{
    if (p) {
        collect(p->left_child);
        order[n_order++] = p;
        collect(p->right_child);
    }
}

void make_threads(threaded_pointer root)
{
    head = new_node('-');
    head->right_child = head;
    head->right_thread = FALSE;
    if (!root) {
        head->left_child = head;
        head->left_thread = TRUE;
        return;
    }
    head->left_child = root;
    head->left_thread = FALSE;

    n_order = 0;
    collect(root);
    for (int i = 0; i < n_order; i++) {
        threaded_pointer p = order[i];
        if (!p->left_child) {
            p->left_thread = TRUE;
            p->left_child = (i == 0) ? head : order[i - 1];
        }
        if (!p->right_child) {
            p->right_thread = TRUE;
            p->right_child = (i == n_order - 1) ? head : order[i + 1];
        }
    }
}

threaded_pointer insucc(threaded_pointer tree)
{
    threaded_pointer temp = tree->right_child;
    if (!tree->right_thread)
        while (!temp->left_thread)
            temp = temp->left_child;
    return temp;
}

void tinorder(threaded_pointer tree)
{
    threaded_pointer temp = tree;
    for (;;) {
        temp = insucc(temp);
        if (temp == tree) break;
        printf("%c ", temp->data);
    }
}

void insert_right(threaded_pointer parent, threaded_pointer child)
{
    threaded_pointer temp;
    child->right_child = parent->right_child;
    child->right_thread = parent->right_thread;
    child->left_child = parent;
    child->left_thread = TRUE;
    parent->right_child = child;
    parent->right_thread = FALSE;
    if (!child->right_thread) {
        temp = insucc(child);
        temp->left_child = child;
    }
}

const char *name(threaded_pointer p) { static char buf[2][8]; static int k; k ^= 1; if (p == head) return "HEAD"; sprintf(buf[k], "%c", p->data); return buf[k]; }

void print_links(void)
{
    int threads = 0;
    printf("  Node | Left link            | Right link\n");
    printf("  -----+----------------------+----------------------\n");
    for (threaded_pointer p = insucc(head); p != head; p = insucc(p)) {
        char l[30], r[30];
        sprintf(l, "%s -> %s", p->left_thread ? "thread" : "child ", name(p->left_child));
        sprintf(r, "%s -> %s", p->right_thread ? "thread" : "child ", name(p->right_child));
        printf("  %-5c| %-21s| %s\n", p->data, l, r);
        threads += p->left_thread + p->right_thread;
    }
    printf("  Number of threads = %d\n", threads);
}

threaded_pointer find(char c)
{
    for (threaded_pointer p = insucc(head); p != head; p = insucc(p))
        if (p->data == c) return p;
    return NULL;
}

int main(void)
{
    char line[300], tokens[MAX];
    int count = 0;

    printf("Enter level-order input (# = no child):\n");
    if (!fgets(line, sizeof line, stdin)) return 0;
    line[strcspn(line, "\n")] = '\0';
    if (!isatty(0)) printf("%s\n", line);
    for (char *tok = strtok(line, " "); tok; tok = strtok(NULL, " "))
        tokens[count++] = tok[0];

    threaded_pointer root = build_level_order(tokens, count);
    int nulls = count_null(root) - (root ? 0 : 1);
    int n = 0;
    for (int i = 0; i < count; i++) if (tokens[i] != '#') n++;
    printf("\nNULL links in the ordinary tree = %d (n + 1 = %d + 1)\n", nulls, n);

    make_threads(root);
    printf("\nThreaded inorder (tinorder, no recursion, no stack): ");
    tinorder(head);
    printf("\n\n");
    print_links();

    char p, c;
    while (1) {
        printf("\nInsert right: enter parent and new child (or q q): ");
        if (scanf(" %c %c", &p, &c) != 2 || p == 'q') { if (!isatty(0)) printf("q q\n"); break; }
        if (!isatty(0)) printf("%c %c\n", p, c);
        threaded_pointer par = find(p);
        if (!par) { printf("  %c not found\n", p); continue; }
        printf("  %c %s a right subtree before the insert\n", p, par->right_thread ? "does NOT have" : "already has");
        insert_right(par, new_node(c));
        printf("  tinorder: ");
        tinorder(head);
        printf("\n\n");
        print_links();
    }
    return 0;
}
