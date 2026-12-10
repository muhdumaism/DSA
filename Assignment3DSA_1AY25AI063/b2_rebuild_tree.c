#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CELLS 128

typedef struct node *tree_pointer;
typedef struct node {
    char data;
    tree_pointer left_child, right_child;
} node;

char pre[50], in[50];
int pre_index, error;
char arr[MAX_CELLS];
tree_pointer ptr_at[MAX_CELLS];
int cells;

tree_pointer build(int in_start, int in_end)
{
    if (in_start > in_end || error) return NULL;
    char c = pre[pre_index++];
    int k;
    for (k = in_start; k <= in_end; k++)
        if (in[k] == c) break;
    if (k > in_end) { error = 1; return NULL; }

    tree_pointer temp = malloc(sizeof(node));
    temp->data = c;
    temp->left_child = build(in_start, k - 1);
    temp->right_child = build(k + 1, in_end);
    return temp;
}

int consistent(void)
{
    int n = strlen(pre);
    if (n != (int)strlen(in)) {
        printf("ERROR: sequences have different lengths.\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++)
            if (pre[i] == pre[j]) { printf("ERROR: '%c' repeats in preorder.\n", pre[i]); return 0; }
        if (!strchr(in, pre[i])) {
            printf("ERROR: '%c' is in preorder but not in inorder.\n", pre[i]);
            return 0;
        }
    }
    return 1;
}

void preorder(tree_pointer p, char *s, int *k) { if (p) { s[(*k)++] = p->data; preorder(p->left_child, s, k); preorder(p->right_child, s, k); } }
void inorder(tree_pointer p, char *s, int *k) { if (p) { inorder(p->left_child, s, k); s[(*k)++] = p->data; inorder(p->right_child, s, k); } }
void postorder(tree_pointer p) { if (p) { postorder(p->left_child); postorder(p->right_child); printf("%c ", p->data); } }

int height(tree_pointer p)
{
    if (!p) return 0;
    int l = height(p->left_child), r = height(p->right_child);
    return 1 + (l > r ? l : r);
}

void to_array(tree_pointer p, int i)
{
    if (!p || i >= MAX_CELLS) return;
    arr[i] = p->data;
    ptr_at[i] = p;
    to_array(p->left_child, 2 * i);
    to_array(p->right_child, 2 * i + 1);
}

void free_tree(tree_pointer p) { if (p) { free_tree(p->left_child); free_tree(p->right_child); free(p); } }

char cell(int i) { return (i >= 1 && i <= cells && arr[i] != ' ') ? arr[i] : '-'; }

int main(void)
{
    char a[50], b[50];
    int test = 1;

    while (1) {
        printf("\nEnter preorder and inorder (or q q to quit): ");
        if (scanf("%49s %49s", pre, in) != 2) break;
        if (!isatty(0)) printf("%s %s\n", pre, in);
        if (strcmp(pre, "q") == 0) break;
        printf("---------- Test %d ----------\n", test++);

        if (!consistent()) continue;
        pre_index = 0; error = 0;
        tree_pointer root = build(0, strlen(in) - 1);
        if (error) { printf("ERROR: sequences do not describe one binary tree.\n"); free_tree(root); continue; }

        printf("(a) Postorder        : "); postorder(root); printf("\n");
        int k = 0; preorder(root, a, &k); a[k] = '\0';
        k = 0; inorder(root, b, &k); b[k] = '\0';
        printf("    Regenerated pre  : %s  -> %s\n", a, strcmp(a, pre) == 0 ? "matches input" : "MISMATCH");
        printf("    Regenerated in   : %s  -> %s\n", b, strcmp(b, in) == 0 ? "matches input" : "MISMATCH");

        int h = height(root), n = strlen(pre);
        cells = (1 << h) - 1;
        memset(arr, ' ', sizeof arr);
        memset(ptr_at, 0, sizeof ptr_at);
        to_array(root, 1);

        printf("\n(b) Array representation (height %d, %d cells):\n    index: ", h, cells);
        for (int i = 1; i <= cells; i++) printf("%3d", i);
        printf("\n    value: ");
        for (int i = 1; i <= cells; i++) printf("%3c", cell(i));
        printf("\n    Cells used = %d, cells wasted = %d - %d = %d\n", n, cells, n, cells - n);

        int i;
        while (1) {
            printf("\n    Enter index i (0 to stop): ");
            if (scanf("%d", &i) != 1) return 0;
            if (!isatty(0)) printf("%d\n", i);
            if (i == 0) break;
            if (i < 1 || i > cells || arr[i] == ' ') { printf("    No node at index %d\n", i); continue; }
            tree_pointer p = ptr_at[i];
            char pl = p->left_child ? p->left_child->data : '-';
            char pr = p->right_child ? p->right_child->data : '-';
            printf("    Node %c at i=%d\n", arr[i], i);
            printf("    parent i/2=%d -> %c\n", i / 2, i == 1 ? '-' : cell(i / 2));
            printf("    left   2i=%d -> %c   (pointer: %c) %s\n", 2 * i, cell(2 * i), pl, cell(2 * i) == pl ? "same" : "DIFFERENT");
            printf("    right  2i+1=%d -> %c (pointer: %c) %s\n", 2 * i + 1, cell(2 * i + 1), pr, cell(2 * i + 1) == pr ? "same" : "DIFFERENT");
        }
        free_tree(root);
    }
    return 0;
}
