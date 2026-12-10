#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    int id;
    char name[16];
} job;

job *queue;
int capacity = 4, front = 0, rear = 0, step = 0;

int read_int(const char *prompt)
{
    int x;
    printf("%s", prompt);
    if (scanf("%d", &x) != 1) exit(0);
    if (!isatty(0)) printf("%d\n", x);
    return x;
}

void trace(const char *op)
{
    printf(" %-3d| %-12s|%5d |%4d |%3d | ", ++step, op, front, rear, capacity);
    for (int i = 0; i < capacity; i++) {
        if (queue[i].id) printf("%d ", queue[i].id);
        else printf("--- ");
    }
    printf("\n");
}

void queue_full(void)
{
    job *new_queue = calloc(2 * capacity, sizeof(job));
    if (new_queue == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }

    int start = (front + 1) % capacity;
    if (start < 2) {

        printf("  >> queue full (not wrapped): copy queue[%d..%d]\n", start, start + capacity - 2);
        memcpy(new_queue, queue + start, (capacity - 1) * sizeof(job));
    } else {

        printf("  >> queue full (wrapped): copy queue[%d..%d] then queue[0..%d]\n",
               start, capacity - 1, rear);
        memcpy(new_queue, queue + start, (capacity - start) * sizeof(job));
        memcpy(new_queue + capacity - start, queue, (rear + 1) * sizeof(job));
    }
    printf("  >> capacity doubled from %d to %d\n", capacity, 2 * capacity);

    front = 2 * capacity - 1;
    rear = capacity - 2;
    capacity *= 2;
    free(queue);
    queue = new_queue;
}

void add_job(job item)
{
    if ((rear + 1) % capacity == front) queue_full();
    rear = (rear + 1) % capacity;
    queue[rear] = item;
}

int process_job(job *out)
{
    if (front == rear) return 0;
    front = (front + 1) % capacity;
    *out = queue[front];
    queue[front].id = 0;
    return 1;
}

void display(void)
{
    if (front == rear) { printf("  Queue is empty.\n"); return; }
    printf("  Jobs in print order: ");
    for (int i = (front + 1) % capacity; ; i = (i + 1) % capacity) {
        printf("%d ", queue[i].id);
        if (i == rear) break;
    }
    printf("\n");
}

int main(void)
{
    queue = calloc(capacity, sizeof(job));
    char op[20];
    job j;

    printf("PRINT SPOOLER  (1.Add  2.Process  3.Display  4.Front/Rear/Capacity  5.Exit)\n\n");
    printf(" %-3s| %-12s|%5s |%4s |%3s | %s\n", "No", "Operation", "front", "rear", "cap", "array [0] [1] [2] ...");
    printf(" ---+-------------+------+-----+----+------------------------\n");
    trace("start");

    while (1) {
        int ch = read_int("\nChoice: ");
        switch (ch) {
        case 1:
            j.id = read_int("  Job id: ");
            printf("  Job name: ");
            scanf("%15s", j.name);
            if (!isatty(0)) printf("%s\n", j.name);
            add_job(j);
            sprintf(op, "add %d", j.id);
            trace(op);
            break;
        case 2:
            if (process_job(&j)) {
                printf("  Printing job %d (%s)\n", j.id, j.name);
                sprintf(op, "process %d", j.id);
                trace(op);
            } else printf("  Queue is empty, nothing to print.\n");
            break;
        case 3:
            display();
            break;
        case 4:
            printf("  front = %d, rear = %d, capacity = %d\n", front, rear, capacity);
            break;
        case 5:
            free(queue);
            printf("  Bye.\n");
            return 0;
        default:
            printf("  Invalid choice.\n");
        }
    }
}
