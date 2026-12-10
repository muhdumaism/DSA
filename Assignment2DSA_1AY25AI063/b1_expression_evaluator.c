#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef enum { lparen, rparen, plus, minus, times, divide, mod, eos, operand } precedence;

int isp[] = { 0, 19, 12, 12, 13, 13, 13, 0 };
int icp[] = { 20, 19, 12, 12, 13, 13, 13, 0 };
char symbols[] = "()+-*/% ";

char expr[100];

precedence *stack = NULL;
int top = -1, capacity = 4;

void push(precedence item)
{
    if (top >= capacity - 1) {
        precedence *temp = realloc(stack, 2 * capacity * sizeof(precedence));
        if (temp == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(1);
        }
        stack = temp;
        printf("        >> stack grew from %d to %d\n", capacity, 2 * capacity);
        capacity *= 2;
    }
    stack[++top] = item;
}

precedence pop(void) { return stack[top--]; }

int *vstack = NULL;
int vtop = -1, vcapacity = 4;

void vpush(int item)
{
    if (vtop >= vcapacity - 1) {
        int *temp = realloc(vstack, 2 * vcapacity * sizeof(int));
        if (temp == NULL) { fprintf(stderr, "Out of memory\n"); exit(1); }
        vstack = temp;
        printf("        >> stack grew from %d to %d\n", vcapacity, 2 * vcapacity);
        vcapacity *= 2;
    }
    vstack[++vtop] = item;
}

int vpop(void) { return vstack[vtop--]; }

precedence get_token(char *s, char *symbol, int *n)
{
    *symbol = s[(*n)++];
    switch (*symbol) {
    case '(': return lparen;
    case ')': return rparen;
    case '+': return plus;
    case '-': return minus;
    case '*': return times;
    case '/': return divide;
    case '%': return mod;
    case '\0': return eos;
    default: return operand;
    }
}

int is_balanced(char *s)
{
    int count = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') count++;
        else if (s[i] == ')') count--;
        if (count < 0) return 0;
    }
    return count == 0;
}

int is_valid(char *s)
{
    for (int i = 0; s[i]; i++)
        if (!strchr("0123456789+-*/%()", s[i])) return 0;
    return 1;
}

void print_op_stack(void)
{
    char buf[64] = "";
    int k = 0;
    for (int i = 1; i <= top; i++) {
        buf[k++] = symbols[stack[i]];
        buf[k++] = ' ';
    }
    buf[k] = '\0';
    printf("%-14s", buf);
}

void postfix(char *in, char *out)
{
    char symbol;
    precedence token;
    int n = 0, k = 0;

    capacity = 4; top = -1;
    stack = malloc(capacity * sizeof(precedence));
    push(eos);

    printf("\n  Conversion to postfix:\n");
    printf("  %-6s| %-14s| %s\n", "Token", "Stack", "Postfix so far");
    printf("  ------+---------------+----------------\n");

    for (token = get_token(in, &symbol, &n); token != eos; token = get_token(in, &symbol, &n)) {
        if (token == operand) {
            out[k++] = symbol; out[k++] = ' ';
        } else if (token == rparen) {
            while (stack[top] != lparen) {
                out[k++] = symbols[pop()]; out[k++] = ' ';
            }
            pop();
        } else {
            while (isp[stack[top]] >= icp[token]) {
                out[k++] = symbols[pop()]; out[k++] = ' ';
            }
            push(token);
        }
        out[k] = '\0';
        printf("  %-6c| ", symbol);
        print_op_stack();
        printf("| %s\n", out);
    }
    while ((token = pop()) != eos) {
        out[k++] = symbols[token]; out[k++] = ' ';
    }
    out[k] = '\0';
    printf("  %-6s| %-14s| %s\n", "end", "", out);
    free(stack);
    stack = NULL;
}

int eval(char *pf)
{
    vcapacity = 4; vtop = -1;
    vstack = malloc(vcapacity * sizeof(int));

    printf("\n  Evaluation of postfix:\n");
    printf("  %-6s| %-20s| %s\n", "Token", "Action", "Stack");
    printf("  ------+---------------------+----------------\n");

    for (int i = 0; pf[i]; i++) {
        char c = pf[i];
        char action[40];
        if (c == ' ') continue;
        if (c >= '0' && c <= '9') {
            vpush(c - '0');
            sprintf(action, "push %c", c);
        } else {
            int op2 = vpop(), op1 = vpop(), r = 0;
            switch (c) {
            case '+': r = op1 + op2; break;
            case '-': r = op1 - op2; break;
            case '*': r = op1 * op2; break;
            case '/': r = op1 / op2; break;
            case '%': r = op1 % op2; break;
            }
            vpush(r);
            sprintf(action, "%d %c %d = %d", op1, c, op2, r);
        }
        printf("  %-6c| %-20s| ", c, action);
        for (int j = 0; j <= vtop; j++) printf("%d ", vstack[j]);
        printf("\n");
    }
    int result = vpop();
    free(vstack);
    vstack = NULL;
    return result;
}

void prefix(char *in, char *out)
{
    char rev[100], tmp[200], symbol;
    precedence st[100], token;
    int len = strlen(in), t = 0, n = 0, k = 0;

    for (int i = 0; i < len; i++) {
        char c = in[len - 1 - i];
        rev[i] = (c == '(') ? ')' : (c == ')') ? '(' : c;
    }
    rev[len] = '\0';

    st[0] = eos;
    for (token = get_token(rev, &symbol, &n); token != eos; token = get_token(rev, &symbol, &n)) {
        if (token == operand) tmp[k++] = symbol;
        else if (token == rparen) {
            while (st[t] != lparen) tmp[k++] = symbols[st[t--]];
            t--;
        } else {
            while (isp[st[t]] > icp[token]) tmp[k++] = symbols[st[t--]];
            st[++t] = token;
        }
    }
    while (st[t] != eos) tmp[k++] = symbols[st[t--]];

    int m = 0;
    for (int i = k - 1; i >= 0; i--) { out[m++] = tmp[i]; out[m++] = ' '; }
    out[m] = '\0';
}

int main(void)
{
    char pf[200], pre[200], line[100];

    while (1) {
        printf("\nEnter infix expression (or q to quit): ");
        if (scanf("%99s", line) != 1) break;
        if (!isatty(0)) printf("%s\n", line);
        if (strcmp(line, "q") == 0) break;
        strcpy(expr, line);

        if (!is_valid(expr)) {
            printf("  Invalid character in expression. Rejected.\n");
            continue;
        }
        if (!is_balanced(expr)) {
            printf("  Parentheses are NOT balanced. Expression rejected.\n");
            continue;
        }
        printf("  Parentheses are balanced.\n");

        postfix(expr, pf);
        printf("\n  Postfix : %s\n", pf);
        prefix(expr, pre);
        printf("  Prefix  : %s\n", pre);
        int result = eval(pf);
        printf("\n  Result  : %d\n", result);
    }
    return 0;
}
