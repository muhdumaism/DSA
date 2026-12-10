#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct node *node_pointer;
typedef struct node {
    char data;
    node_pointer link;
} node;

node_pointer top = NULL;
node_pointer front = NULL, rear = NULL;
int freed = 0;

void push(char c)
{
    node_pointer temp = malloc(sizeof(node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = c;
    temp->link = top;
    top = temp;
}

char pop(void)
{
    node_pointer temp = top;
    char c = temp->data;
    top = temp->link;
    free(temp);
    freed++;
    return c;
}

void addq(char c)
{
    node_pointer temp = malloc(sizeof(node));
    if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
    temp->data = c;
    temp->link = NULL;
    if (front) rear->link = temp;
    else front = temp;
    rear = temp;
}

char deleteq(void)
{
    node_pointer temp = front;
    char c = temp->data;
    front = temp->link;
    if (front == NULL) rear = NULL;
    free(temp);
    freed++;
    return c;
}

void show(const char *label, node_pointer p)
{
    printf("  %-24s", label);
    for (; p; p = p->link) printf("%c ", p->data);
    printf("\n");
}

int main(void)
{
    char word[100];

    while (1) {
        printf("\nEnter a word (or q to quit): ");
        if (scanf("%99s", word) != 1) break;
        if (!isatty(0)) printf("%s\n", word);
        if (strcmp(word, "q") == 0) break;

        int n = strlen(word);
        freed = 0;
        for (int i = 0; i < n; i++) {
            push(word[i]);
            addq(word[i]);
        }
        show("Stack (top -> bottom):", top);
        show("Queue (front -> rear):", front);

        printf("\n  Step | pop | dequeue | match?\n");
        printf("  -----+-----+---------+-------\n");
        int is_pal = 1;
        for (int i = 1; top; i++) {
            char a = pop();
            char b = deleteq();
            printf("  %-5d|  %c  |    %c    | %s\n", i, a, b, a == b ? "yes" : "NO");
            if (a != b) is_pal = 0;
        }

        printf("\n  \"%s\" %s a palindrome.\n", word, is_pal ? "IS" : "is NOT");
        printf("  Nodes freed: %d (stack %d + queue %d). Stack empty: %s, Queue empty: %s\n",
               freed, n, n, top ? "no" : "yes", front ? "no" : "yes");
    }
    return 0;
}
