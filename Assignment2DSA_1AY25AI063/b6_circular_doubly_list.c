#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct node *node_pointer;
typedef struct node {
    node_pointer llink;
    int data;
    node_pointer rlink;
} node;

node_pointer head;

int read_int(const char *prompt)
{
    int x;
    printf("%s", prompt);
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d\n", x);
    return x;
}

node_pointer new_node(int data)
{
    node_pointer temp = malloc(sizeof(node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = data;
    return temp;
}

void dinsert(node_pointer node, node_pointer newnode)
{
    newnode->llink = node;
    newnode->rlink = node->rlink;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(node_pointer node, node_pointer deleted)
{
    if (node == deleted) {
        printf("  Deletion of head node not permitted.\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    printf("  Deleted %d\n", deleted->data);
    free(deleted);
}

node_pointer find(int key)
{
    for (node_pointer p = head->rlink; p != head; p = p->rlink)
        if (p->data == key) return p;
    return NULL;
}

int verify(void)
{
    node_pointer p = head;
    do {
        if (p->llink->rlink != p || p->rlink->llink != p) return 0;
        p = p->rlink;
    } while (p != head);
    return 1;
}

void display(void)
{
    node_pointer p;
    if (head->rlink == head) {
        printf("  List is empty (head->llink == head->rlink == head: %s)\n",
               (head->llink == head && head->rlink == head) ? "yes" : "no");
    } else {
        printf("  Forward : HEAD");
        for (p = head->rlink; p != head; p = p->rlink) printf(" <-> %d", p->data);
        printf(" <-> HEAD\n");
        printf("  Backward: HEAD");
        for (p = head->llink; p != head; p = p->llink) printf(" <-> %d", p->data);
        printf(" <-> HEAD\n");
    }
    printf("  verify(): %s\n", verify() ? "OK - ptr == ptr->llink->rlink == ptr->rlink->llink for every node"
                                        : "FAILED");
}

int main(void)
{
    int ch, x, key;
    node_pointer p;

    head = malloc(sizeof(node));
    head->llink = head->rlink = head;
    head->data = 0;

    printf("CIRCULAR DOUBLY LINKED LIST (with head node)\n");
    printf("1.Insert at end  2.Insert after key  3.Delete key  4.Try deleting head\n");
    printf("5.Delete all  6.Display  0.Exit\n");

    while (1) {
        ch = read_int("\nChoice: ");
        switch (ch) {
        case 1:
            x = read_int("  Value: ");
            dinsert(head->llink, new_node(x));
            display();
            break;
        case 2:
            key = read_int("  After key: ");
            x = read_int("  Value: ");
            if ((p = find(key)) == NULL) printf("  Key %d not found\n", key);
            else dinsert(p, new_node(x));
            display();
            break;
        case 3:
            key = read_int("  Key to delete: ");
            if ((p = find(key)) == NULL) printf("  Key %d not found\n", key);
            else ddelete(head, p);
            display();
            break;
        case 4:
            ddelete(head, head);
            display();
            break;
        case 5:
            while (head->rlink != head) ddelete(head, head->rlink);
            display();
            break;
        case 6:
            display();
            break;
        case 0:
            while (head->rlink != head) ddelete(head, head->rlink);
            free(head);
            printf("  Bye.\n");
            return 0;
        default:
            printf("  Invalid choice\n");
        }
    }
}
