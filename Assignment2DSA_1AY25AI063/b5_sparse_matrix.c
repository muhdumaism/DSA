#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;
typedef struct matrix_node *matrix_pointer;
typedef struct {
    int row;
    int col;
    int value;
} entry_node;
typedef struct matrix_node {
    matrix_pointer down;
    matrix_pointer right;
    tagfield tag;
    union {
        matrix_pointer next;
        entry_node entry;
    } u;
} matrix_node;

matrix_pointer hdnode[MAX_SIZE];
int node_count = 0;

int read_int(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d ", x);
    return x;
}

matrix_pointer new_node(void)
{
    matrix_pointer temp = malloc(sizeof(matrix_node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    node_count++;
    return temp;
}

matrix_pointer mread(void)
{
    int num_rows, num_cols, num_terms, num_heads, i;
    int row, col, value, current_row;
    matrix_pointer temp, last, node;

    printf("Enter rows cols terms: ");
    num_rows = read_int();
    num_cols = read_int();
    num_terms = read_int();
    printf("\n");
    num_heads = (num_cols > num_rows) ? num_cols : num_rows;

    node = new_node();
    node->tag = entry;
    node->u.entry.row = num_rows;
    node->u.entry.col = num_cols;
    node->u.entry.value = num_terms;

    if (!num_heads) {
        node->right = node;
        return node;
    }

    for (i = 0; i < num_heads; i++) {
        temp = new_node();
        hdnode[i] = temp;
        hdnode[i]->tag = head;
        hdnode[i]->right = temp;
        hdnode[i]->down = temp;
        hdnode[i]->u.next = temp;
    }

    current_row = 0;
    last = hdnode[0];
    for (i = 0; i < num_terms; i++) {
        printf("Enter triple %d (row col value): ", i + 1);
        row = read_int();
        col = read_int();
        value = read_int();
        printf("\n");
        if (row > current_row) {
            last->right = hdnode[current_row];
            current_row = row;
            last = hdnode[row];
        }
        temp = new_node();
        temp->tag = entry;
        temp->u.entry.row = row;
        temp->u.entry.col = col;
        temp->u.entry.value = value;
        last->right = temp;
        last = temp;
        hdnode[col]->u.next->down = temp;
        hdnode[col]->u.next = temp;
    }
    last->right = hdnode[current_row];

    for (i = 0; i < num_cols; i++)
        hdnode[i]->u.next->down = hdnode[i];

    for (i = 0; i < num_heads - 1; i++)
        hdnode[i]->u.next = hdnode[i + 1];
    hdnode[num_heads - 1]->u.next = node;
    node->right = hdnode[0];
    return node;
}

void print_matrix(matrix_pointer node)
{
    int rows = node->u.entry.row, cols = node->u.entry.col;
    matrix_pointer head_ptr = node->right;

    printf("\nMatrix (walking the row lists):\n");
    for (int i = 0; i < rows; i++, head_ptr = head_ptr->u.next) {
        matrix_pointer p = head_ptr->right;
        printf("   ");
        for (int j = 0; j < cols; j++) {
            if (p != head_ptr && p->u.entry.col == j) {
                printf("%5d", p->u.entry.value);
                p = p->right;
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
    }
}

void column_sums(matrix_pointer node)
{
    int cols = node->u.entry.col;
    matrix_pointer head_ptr = node->right;

    printf("\nColumn sums (walking the column lists):\n");
    for (int j = 0; j < cols; j++, head_ptr = head_ptr->u.next) {
        int sum = 0;
        printf("   Column %d: ", j);
        for (matrix_pointer p = head_ptr->down; p != head_ptr; p = p->down) {
            printf("%d ", p->u.entry.value);
            sum += p->u.entry.value;
        }
        printf("-> sum = %d\n", sum);
    }
}

void mfree(matrix_pointer node)
{
    matrix_pointer x, y, head_ptr = node->right;
    int freed = 0;
    while (head_ptr != node) {
        y = head_ptr->right;
        while (y != head_ptr) {
            x = y;
            y = y->right;
            free(x);
            freed++;
        }
        x = head_ptr;
        head_ptr = head_ptr->u.next;
        free(x);
        freed++;
    }
    free(node);
    freed++;
    printf("\nFreed %d nodes.\n", freed);
}

int main(void)
{
    int test = 1;
    while (1) {
        int c;
        while ((c = getchar()) == ' ' || c == '\n')
            ;
        if (c == EOF) break;
        ungetc(c, stdin);

        node_count = 0;
        printf("\n========== Test %d ==========\n", test++);
        matrix_pointer m = mread();
        int rows = m->u.entry.row, cols = m->u.entry.col, terms = m->u.entry.value;
        int maxrc = rows > cols ? rows : cols;

        print_matrix(m);

        printf("\nNodes allocated            = %d\n", node_count);
        printf("max(rows, cols) + terms + 1 = max(%d, %d) + %d + 1 = %d\n",
               rows, cols, terms, maxrc + terms + 1);
        printf("Check: %s\n", node_count == maxrc + terms + 1 ? "EQUAL (correct)" : "NOT EQUAL");

        column_sums(m);
        mfree(m);
    }
    return 0;
}
