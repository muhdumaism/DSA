#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct node *tree_pointer;
typedef struct node {
    int key;
    tree_pointer left_child, right_child;
} node;

tree_pointer root = NULL;

int read_int(const char *prompt)
{
    int x;
    printf("%s", prompt);
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d\n", x);
    return x;
}

tree_pointer modified_search(tree_pointer tree, int key)
{
    tree_pointer parent = NULL;
    while (tree) {
        if (key == tree->key) return NULL;
        parent = tree;
        tree = (key < tree->key) ? tree->left_child : tree->right_child;
    }
    return parent;
}

void insert(int key)
{
    tree_pointer temp, parent;
    if (root && (parent = modified_search(root, key)) == NULL) {
        printf("  %d is a duplicate, rejected\n", key);
        return;
    }
    temp = malloc(sizeof(node));
    temp->key = key;
    temp->left_child = temp->right_child = NULL;
    if (!root) root = temp;
    else if (key < parent->key) parent->left_child = temp;
    else parent->right_child = temp;
}

tree_pointer search(tree_pointer tree, int key)
{
    if (!tree) return NULL;
    if (key == tree->key) return tree;
    if (key < tree->key) return search(tree->left_child, key);
    return search(tree->right_child, key);
}

tree_pointer iter_search(tree_pointer tree, int key)
{
    while (tree) {
        if (key == tree->key) return tree;
        tree = (key < tree->key) ? tree->left_child : tree->right_child;
    }
    return NULL;
}

void delete(int key)
{
    tree_pointer parent = NULL, p = root, child;

    while (p && p->key != key) {
        parent = p;
        p = (key < p->key) ? p->left_child : p->right_child;
    }
    if (!p) { printf("  %d not found\n", key); return; }

    if (p->left_child && p->right_child) {
        tree_pointer max_parent = p, max = p->left_child;
        while (max->right_child) {
            max_parent = max;
            max = max->right_child;
        }
        printf("  Deleting %d: Case 3 (two children), replaced by %d (largest in left subtree)\n", key, max->key);
        p->key = max->key;
        if (max_parent == p) max_parent->left_child = max->left_child;
        else max_parent->right_child = max->left_child;
        free(max);
        return;
    }

    if (!p->left_child && !p->right_child) {
        printf("  Deleting %d: Case 1 (leaf node)\n", key);
        child = NULL;
    } else {
        child = p->left_child ? p->left_child : p->right_child;
        printf("  Deleting %d: Case 2 (one child %d)\n", key, child->key);
    }
    if (!parent) root = child;
    else if (parent->left_child == p) parent->left_child = child;
    else parent->right_child = child;
    free(p);
}

void inorder(tree_pointer p) { if (p) { inorder(p->left_child); printf("%d ", p->key); inorder(p->right_child); } }

int height(tree_pointer p)
{
    if (!p) return 0;
    int l = height(p->left_child), r = height(p->right_child);
    return 1 + (l > r ? l : r);
}

int count(tree_pointer p) { return p ? 1 + count(p->left_child) + count(p->right_child) : 0; }

void shape(tree_pointer p, int level)
{
    if (!p) return;
    shape(p->right_child, level + 1);
    printf("  ");
    for (int i = 0; i < level; i++) printf("      ");
    printf("%d\n", p->key);
    shape(p->left_child, level + 1);
}

void free_tree(tree_pointer p) { if (p) { free_tree(p->left_child); free_tree(p->right_child); free(p); } }

int main(void)
{
    int ch, k, key;
    tree_pointer t;

    printf("BST DICTIONARY\n");
    printf("1.Insert keys  2.Search  3.Delete  4.Inorder  5.Min/Max/Height/Count\n");
    printf("6.Show tree shape  7.Clear tree  0.Exit\n");

    while (1) {
        ch = read_int("\nChoice: ");
        switch (ch) {
        case 1:
            k = read_int("  How many keys: ");
            printf("  Keys: ");
            int keys[100];
            for (int i = 0; i < k; i++) {
                scanf("%d", &keys[i]);
                if (!isatty(0)) printf("%d ", keys[i]);
            }
            printf("\n");
            for (int i = 0; i < k; i++) insert(keys[i]);
            break;
        case 2:
            key = read_int("  Key to search: ");
            t = search(root, key);
            printf("  Recursive search: %s\n", t ? "found" : "not found");
            t = iter_search(root, key);
            printf("  Iterative search: %s\n", t ? "found" : "not found");
            break;
        case 3:
            key = read_int("  Key to delete: ");
            delete(key);
            printf("  Inorder: "); inorder(root); printf("\n");
            printf("  Tree shape (root on the left, right subtree above):\n");
            shape(root, 0);
            break;
        case 4:
            printf("  Inorder: "); inorder(root); printf("\n");
            break;
        case 5:
            if (!root) { printf("  Tree is empty\n"); break; }
            for (t = root; t->left_child; t = t->left_child) ;
            printf("  Minimum = %d\n", t->key);
            for (t = root; t->right_child; t = t->right_child) ;
            printf("  Maximum = %d\n", t->key);
            printf("  Height  = %d\n", height(root));
            printf("  Nodes   = %d\n", count(root));
            break;
        case 6:
            printf("  Tree shape (root on the left, right subtree above):\n");
            shape(root, 0);
            break;
        case 7:
            free_tree(root);
            root = NULL;
            printf("  Tree cleared\n");
            break;
        case 0:
            free_tree(root);
            printf("  Bye.\n");
            return 0;
        default:
            printf("  Invalid choice\n");
        }
    }
}
