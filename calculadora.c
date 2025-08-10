#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define STACK_MAX 100

typedef struct
{
    double items[STACK_MAX];
    int top;
} Stack;

void init(Stack *s) { s->top = 0; }
int is_empty(const Stack *s) { return s->top == 0; }
int is_full(const Stack *s) { return s->top >= STACK_MAX; }

void push(Stack *s, double v)
{
    if (is_full(s))
    {
        fprintf(stderr, "Error: pila llena\n");
        return;
    }
    s->items[s->top++] = v;
}

double pop(Stack *s)
{
    if (is_empty(s))
    {
        fprintf(stderr, "Error: pila vacía\n");
        return 0.0;
    }
    return s->items[--s->top];
}

double peek(const Stack *s)
{
    if (is_empty(s))
    {
        fprintf(stderr, "Error: pila vacía\n");
        return 0.0;
    }
    return s->items[s->top - 1];
}

void dup_top(Stack *s)
{
    if (!is_empty(s))
        push(s, peek(s));
}

void swap_top(Stack *s)
{
    if (s->top >= 2)
    {
        double a = pop(s);
        double b = pop(s);
        push(s, a);
        push(s, b);
    }
}

void clear_stack(Stack *s) { s->top = 0; }

int is_number(const char *tok, double *out)
{
    char *endptr;
    double val = strtod(tok, &endptr);
    if (*endptr == '\0')
    {
        *out = val;
        return 1;
    }
    return 0;
}

void process_token(Stack *s, const char *tok)
{
    double val;
    if (is_number(tok, &val))
    {
        push(s, val);
        return;
    }

    if (strcmp(tok, "+") == 0 && s->top >= 2)
        push(s, pop(s) + pop(s));
    else if (strcmp(tok, "-") == 0 && s->top >= 2)
    {
        double b = pop(s);
        push(s, pop(s) - b);
    }
    else if (strcmp(tok, "*") == 0 && s->top >= 2)
        push(s, pop(s) * pop(s));
    else if (strcmp(tok, "/") == 0 && s->top >= 2)
    {
        double b = pop(s);
        if (b != 0.0)
            push(s, pop(s) / b);
        else
            fprintf(stderr, "Error: división por cero\n");
    }
    else if (strcmp(tok, "pow") == 0 && s->top >= 2)
    {
        double b = pop(s);
        push(s, pow(pop(s), b));
    }
    else if (strcmp(tok, "sin") == 0 && !is_empty(s))
        push(s, sin(pop(s)));
    else if (strcmp(tok, "cos") == 0 && !is_empty(s))
        push(s, cos(pop(s)));
    else if (strcmp(tok, "tan") == 0 && !is_empty(s))
        push(s, tan(pop(s)));
    else if (strcmp(tok, "exp") == 0 && !is_empty(s))
        push(s, exp(pop(s)));
    else if (strcmp(tok, "log") == 0 && !is_empty(s))
    {
        double x = pop(s);
        if (x > 0)
            push(s, log(x));
        else
            fprintf(stderr, "Error: log dominio x>0\n");
    }
    else if (strcmp(tok, "sqrt") == 0 && !is_empty(s))
    {
        double x = pop(s);
        if (x >= 0)
            push(s, sqrt(x));
        else
            fprintf(stderr, "Error: sqrt dominio x>=0\n");
    }
    else if (strcmp(tok, "p") == 0 && !is_empty(s))
        printf("= %.10g\n", peek(s));
    else if (strcmp(tok, "f") == 0)
    {
        for (int i = 0; i < s->top; ++i)
            printf("[%d] %.10g\n", i, s->items[i]);
    }
    else if (strcmp(tok, "d") == 0)
        dup_top(s);
    else if (strcmp(tok, "s") == 0)
        swap_top(s);
    else if (strcmp(tok, "c") == 0)
        clear_stack(s);
    else if (strcmp(tok, "q") == 0)
        exit(0);
    else
        fprintf(stderr, "Token desconocido: '%s'\n", tok);
}

int main(void)
{
    Stack s;
    init(&s);
    char line[1024];
    printf("Calculadora RPN. Escribe 'q' para salir.\n");
    while (1)
    {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin))
            break;
        char *tok = strtok(line, " \t\n");
        while (tok)
        {
            process_token(&s, tok);
            tok = strtok(NULL, " \t\n");
        }
    }
    return 0;
}
