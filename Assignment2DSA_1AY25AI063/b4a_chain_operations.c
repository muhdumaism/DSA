#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct list_node *list_pointer;
typedef struct list_node {
    int data;
    list_pointer link;
} list_node;

int read_int(const char *prompt)
{
    int x;
    printf("%s", prompt);
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d\n", x);
    return x;
}

list_pointer new_node(int data)
{
    list_pointer temp = malloc(sizeof(list_node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = data;
    temp->link = NULL;
    return temp;
}

void insert_front(list_pointer *ptr, int data)
{
    list_pointer temp = new_node(data);
    temp->link = *ptr;
    *ptr = temp;
}

void insert_end(list_pointer *ptr, int data)
{
    list_pointer temp = new_node(data), p;
    if (*ptr == NULL) { *ptr = temp; return; }
    for (p = *ptr; p->link; p = p->link)
        ;
    p->link = temp;
}

int insert_after(list_pointer ptr, int key, int data)
{
    for (; ptr; ptr = ptr->link)
        if (ptr->data == key) {
            list_pointer temp = new_node(data);
            temp->link = ptr->link;
            ptr->link = temp;
            return 1;
        }
    return 0;
}

int delete_key(list_pointer *ptr, int key)
{
    list_pointer trail = NULL, p = *ptr;
    while (p && p->data != key) {
        trail = p;
        p = p->link;
    }
    if (p == NULL) return 0;
    if (trail == NULL) {
        *ptr = p->link;
        printf("  (first-node case)\n");
    } else {
        trail->link = p->link;
        printf("  (middle/last-node case, trail = %d)\n", trail->data);
    }
    free(p);
    return 1;
}

int search(list_pointer ptr, int key)
{
    for (int pos = 1; ptr; ptr = ptr->link, pos++)
        if (ptr->data == key) return pos;
    return 0;
}

void display(list_pointer ptr)
{
    printf("  List: ");
    if (ptr == NULL) { printf("(empty)\n"); return; }
    for (; ptr; ptr = ptr->link)
        printf("%d%s", ptr->data, ptr->link ? " -> " : " -> NULL\n");
}

int length(list_pointer ptr)
{
    int count = 0;
    for (; ptr; ptr = ptr->link) count++;
    return count;
}

list_pointer invert(list_pointer lead)
{
    list_pointer middle = NULL, trail;
    while (lead) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    return middle;
}

list_pointer concatenate(list_pointer ptr1, list_pointer ptr2)
{
    list_pointer temp;
    if (ptr1 == NULL) return ptr2;
    if (ptr2 == NULL) return ptr1;
    for (temp = ptr1; temp->link; temp = temp->link)
        ;
    temp->link = ptr2;
    return ptr1;
}

void free_list(list_pointer ptr)
{
    list_pointer temp;
    while (ptr) {
        temp = ptr;
        ptr = ptr->link;
        free(temp);
    }
}

int main(void)
{
    list_pointer list = NULL, list2;
    int ch, x, key, cnt, pos;

    printf("CHAIN TOOLKIT\n");
    printf("1.Insert front  2.Insert end  3.Insert after key  4.Delete key  5.Search\n");
    printf("6.Display  7.Length  8.Invert  9.Concatenate  0.Exit\n");

    while (1) {
        ch = read_int("\nChoice: ");
        switch (ch) {
        case 1:
            x = read_int("  Value: ");
            insert_front(&list, x);
            display(list);
            break;
        case 2:
            x = read_int("  Value: ");
            insert_end(&list, x);
            display(list);
            break;
        case 3:
            key = read_int("  After key: ");
            x = read_int("  Value: ");
            if (!insert_after(list, key, x)) printf("  Key %d not found\n", key);
            display(list);
            break;
        case 4:
            key = read_int("  Key to delete: ");
            if (!delete_key(&list, key)) printf("  Key %d not found\n", key);
            else printf("  Deleted %d\n", key);
            display(list);
            break;
        case 5:
            key = read_int("  Key to search: ");
            pos = search(list, key);
            if (pos) printf("  %d found at position %d\n", key, pos);
            else printf("  %d not found\n", key);
            break;
        case 6:
            display(list);
            break;
        case 7:
            printf("  Length = %d\n", length(list));
            break;
        case 8:
            list = invert(list);
            printf("  Inverted.\n");
            display(list);
            break;
        case 9:
            list2 = NULL;
            cnt = read_int("  Number of nodes in second chain: ");
            for (int i = 0; i < cnt; i++) {
                x = read_int("  Value: ");
                insert_end(&list2, x);
            }
            printf("  Second chain:\n");
            display(list2);
            list = concatenate(list, list2);
            printf("  After concatenation:\n");
            display(list);
            break;
        case 0:
            free_list(list);
            printf("  All nodes freed. Bye.\n");
            return 0;
        default:
            printf("  Invalid choice\n");
        }
    }
}
