#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS + 1];
int n;

void show_state(void)
{
    printf("    top[]      : ");
    for (int i = 0; i < n; i++) printf("%3d ", top[i]);
    printf("\n    boundary[] : ");
    for (int i = 0; i <= n; i++) printf("%3d ", boundary[i]);
    printf("\n    index      : ");
    for (int k = 0; k < MEMORY_SIZE; k++) printf("%3d ", k);
    printf("\n    memory     : ");
    for (int k = 0; k < MEMORY_SIZE; k++) {
        int used = 0;
        for (int s = 0; s < n; s++)
            if (k > boundary[s] && k <= top[s]) used = 1;
        if (used) printf("%3d ", memory[k]);
        else printf("  . ");
    }
    printf("\n    owner      : ");
    for (int k = 0; k < MEMORY_SIZE; k++) {
        int owner = -1;
        for (int s = 0; s < n; s++)
            if (k > boundary[s] && k <= boundary[s + 1]) owner = s;
        printf(" S%d ", owner);
    }
    printf("\n");
}

int stack_full(int i)
{
    int j, k;

    for (j = i + 1; j < n; j++)
        if (top[j] < boundary[j + 1]) break;
    if (j < n) {
        for (k = top[j]; k > boundary[i + 1]; k--)
            memory[k + 1] = memory[k];
        for (k = i + 1; k <= j; k++) {
            boundary[k]++;
            top[k]++;
        }
        printf("    stack_full(%d): space on RIGHT in stack %d, shift stacks %d..%d right\n",
               i, j, i + 1, j);
        return 0;
    }

    for (j = i - 1; j >= 0; j--)
        if (top[j] < boundary[j + 1]) break;
    if (j >= 0) {
        for (k = boundary[j + 1] + 1; k <= top[i]; k++)
            memory[k - 1] = memory[k];
        for (k = j + 1; k <= i; k++) {
            boundary[k]--;
            top[k]--;
        }
        printf("    stack_full(%d): space on LEFT in stack %d, shift stacks %d..%d left\n",
               i, j, j + 1, i);
        return 0;
    }

    printf("    stack_full(%d): no space on right or left\n", i);
    return 1;
}

void add(int i, int item)
{
    if (top[i] == boundary[i + 1])
        if (stack_full(i)) {
            printf("    ERROR: memory full, cannot push %d on stack %d\n", item, i);
            return;
        }
    memory[++top[i]] = item;
    printf("    pushed %d on stack %d\n", item, i);
}

int delete(int i)
{
    if (top[i] == boundary[i]) {
        printf("    stack %d is empty\n", i);
        return -1;
    }
    int item = memory[top[i]--];
    printf("    popped %d from stack %d\n", item, i);
    return item;
}

int main(void)
{
    char cmd;
    int i, item;

    printf("Enter number of stacks n: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STACKS) return 1;
    if (!isatty(0)) printf("%d\n", n);

    for (i = 0; i < n; i++)
        top[i] = boundary[i] = (MEMORY_SIZE / n) * i - 1;
    boundary[n] = MEMORY_SIZE - 1;

    printf("\nInitial state (MEMORY_SIZE = %d):\n", MEMORY_SIZE);
    show_state();
    printf("\nCommands: p i item = push,  d i = pop,  q = quit\n");

    while (1) {
        printf("\n> ");
        if (scanf(" %c", &cmd) != 1 || cmd == 'q') {
            if (!isatty(0)) printf("q\n");
            break;
        }
        if (cmd == 'p') {
            scanf("%d %d", &i, &item);
            if (!isatty(0)) printf("p %d %d\n", i, item);
            if (i < 0 || i >= n) { printf("    invalid stack\n"); continue; }
            add(i, item);
        } else if (cmd == 'd') {
            scanf("%d", &i);
            if (!isatty(0)) printf("d %d\n", i);
            if (i < 0 || i >= n) { printf("    invalid stack\n"); continue; }
            delete(i);
        } else {
            printf("    unknown command\n");
            continue;
        }
        show_state();
    }
    return 0;
}
