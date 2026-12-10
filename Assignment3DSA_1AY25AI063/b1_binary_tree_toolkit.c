#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX 100

typedef struct node *tree_pointer;
typedef struct node {
    char data;
    tree_pointer left_child, right_child;
} node;

tree_pointer new_node(char data)
{
    tree_pointer temp = malloc(sizeof(node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = data;
    temp->left_child = temp->right_child = NULL;
    return temp;
}

tree_pointer build_level_order(char tokens[], int count)
{
    tree_pointer queue[MAX];
    int front = 0, rear = 0, i = 0;

    if (count == 0 || tokens[0] == '#') return NULL;
    tree_pointer root = new_node(tokens[i++]);
    queue[rear++] = root;

    while (front < rear && i < count) {
        tree_pointer cur = queue[front++];
        if (i < count) {
            if (tokens[i] != '#') {
                cur->left_child = new_node(tokens[i]);
                queue[rear++] = cur->left_child;
            }
            i++;
        }
        if (i < count) {
            if (tokens[i] != '#') {
                cur->right_child = new_node(tokens[i]);
                queue[rear++] = cur->right_child;
            }
            i++;
        }
    }
    return root;
}

void preorder(tree_pointer ptr)
{
    if (ptr) {
        printf("%c ", ptr->data);
        preorder(ptr->left_child);
        preorder(ptr->right_child);
    }
}

void inorder(tree_pointer ptr)
{
    if (ptr) {
        inorder(ptr->left_child);
        printf("%c ", ptr->data);
        inorder(ptr->right_child);
    }
}

void postorder(tree_pointer ptr)
{
    if (ptr) {
        postorder(ptr->left_child);
        postorder(ptr->right_child);
        printf("%c ", ptr->data);
    }
}

void iter_inorder(tree_pointer node)
{
    tree_pointer stack[MAX];
    int top = -1;

    for (;;) {
        for (; node; node = node->left_child)
            stack[++top] = node;
        if (top == -1) break;
        node = stack[top--];
        printf("%c ", node->data);
        node = node->right_child;
    }
}

void level_order(tree_pointer ptr)
{
    tree_pointer queue[MAX];
    int front = 0, rear = 0;

    if (!ptr) return;
    queue[rear++] = ptr;
    while (front < rear) {
        ptr = queue[front++];
        printf("%c ", ptr->data);
        if (ptr->left_child) queue[rear++] = ptr->left_child;
        if (ptr->right_child) queue[rear++] = ptr->right_child;
    }
}

int count_nodes(tree_pointer ptr)
{
    if (!ptr) return 0;
    return 1 + count_nodes(ptr->left_child) + count_nodes(ptr->right_child);
}

int count_leaves(tree_pointer ptr)
{
    if (!ptr) return 0;
    if (!ptr->left_child && !ptr->right_child) return 1;
    return count_leaves(ptr->left_child) + count_leaves(ptr->right_child);
}

int count_degree2(tree_pointer ptr)
{
    if (!ptr) return 0;
    return (ptr->left_child && ptr->right_child) + count_degree2(ptr->left_child) + count_degree2(ptr->right_child);
}

int height(tree_pointer ptr)
{
    if (!ptr) return 0;
    int l = height(ptr->left_child), r = height(ptr->right_child);
    return 1 + (l > r ? l : r);
}

void free_tree(tree_pointer ptr)
{
    if (ptr) {
        free_tree(ptr->left_child);
        free_tree(ptr->right_child);
        free(ptr);
    }
}

int main(void)
{
    char line[300], tokens[MAX];
    int test = 1;

    while (1) {
        printf("\nEnter level-order input (# = no child, q = quit):\n");
        if (!fgets(line, sizeof line, stdin)) break;
        line[strcspn(line, "\n")] = '\0';
        if (!isatty(0)) printf("%s\n", line);
        if (strcmp(line, "q") == 0) break;

        int count = 0;
        for (char *tok = strtok(line, " "); tok; tok = strtok(NULL, " "))
            tokens[count++] = tok[0];

        printf("---------- Test %d ----------\n", test++);
        tree_pointer root = build_level_order(tokens, count);

        if (!root) {
            printf("Tree is empty.\n");
            printf("Nodes = 0, Leaves = 0, Degree-2 = 0, Height = 0\n");
            continue;
        }

        printf("Preorder           : "); preorder(root); printf("\n");
        printf("Inorder            : "); inorder(root); printf("\n");
        printf("Inorder (iterative): "); iter_inorder(root); printf("\n");
        printf("Postorder          : "); postorder(root); printf("\n");
        printf("Level order        : "); level_order(root); printf("\n");

        int n = count_nodes(root), n0 = count_leaves(root), n2 = count_degree2(root), h = height(root);
        int max_nodes = (1 << h) - 1;
        printf("\nNodes = %d, Leaves (n0) = %d, Degree-2 (n2) = %d, Degree-1 (n1) = %d, Height = %d\n",
               n, n0, n2, n - n0 - n2, h);
        printf("Check n0 = n2 + 1 : %d = %d + 1 -> %s\n", n0, n2, n0 == n2 + 1 ? "TRUE" : "FALSE");
        printf("Max nodes for depth %d = 2^%d - 1 = %d\n", h, h, max_nodes);
        printf("Full binary tree  : %s\n", n == max_nodes ? "YES" : "NO");
        free_tree(root);
    }
    return 0;
}
