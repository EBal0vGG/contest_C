#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Стек для чисел
typedef struct {
    long long *data;
    int capacity;
    int top;
} Stack_num;

Stack_num *init_stack_num(void) {
    Stack_num *stack = (Stack_num *) malloc(sizeof(Stack_num));
    stack->data = (long long *) malloc(32 * sizeof(long long));
    stack->capacity = 32;
    stack->top = -1;
    return stack;
}

void push_num(Stack_num *stack, long long value) {
    if (stack->top == stack->capacity - 1) {
        stack->capacity *= 2;
        long long *new_data = (long long *) realloc(stack->data, stack->capacity * sizeof(long long));
        if (new_data) {
            stack->data = new_data;
        } else {
            printf("Memory error.\n");
            exit(1);
        }
    }
    stack->data[++stack->top] = value;
}

long long pop_num(Stack_num *stack) {
    return stack->data[stack->top--];
}

int is_empty_num(Stack_num *stack) {
    return stack->top == -1;
}

void destroy_stack_num(Stack_num *stack) {
    free(stack->data);
    stack->data = NULL;
    stack->capacity = 0;
    stack->top = -1;
    free(stack);
}

// Стек для операторов
typedef struct {
    char *data;
    int capacity;
    int top;
} Stack_op;

Stack_op *init_stack_op(void) {
    Stack_op *stack = (Stack_op *) malloc(sizeof(Stack_op));
    stack->data = (char *) malloc(32 * sizeof(char));
    stack->capacity = 32;
    stack->top = -1;
    return stack;
}

void push_op(Stack_op *stack, char op) {
    if (stack->top == stack->capacity - 1) {
        stack->capacity *= 2;
        char *new_data = (char *) realloc(stack->data, stack->capacity * sizeof(char));
        if (new_data) {
            stack->data = new_data;
        } else {
            printf("Memory error.\n");
            exit(1);
        }
    }
    stack->data[++stack->top] = op;
}

char pop_op(Stack_op *stack) {
    return stack->data[stack->top--];
}

char peek_op(Stack_op *stack) {
    return stack->data[stack->top];
}

int is_empty_op(Stack_op *stack) {
    return stack->top == -1;
}

void destroy_stack_op(Stack_op *stack) {
    free(stack->data);
    stack->data = NULL;
    stack->capacity = 0;
    stack->top = -1;
    free(stack);
}

// Функция для проверки приоритета операторов
int precedence(char op) {
    if (op == '(')
        return 0;
    else if (op == '+' || op == '-')
        return 1;
    else if (op == '*' || op == '/')
        return 2;
    return -1;
}

// Функция для выполнения операций
long long perform_operation(long long a, long long b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default : return 0;
    }
}

long long calculate_expression(FILE *file) {
    Stack_op *operators = init_stack_op();
    Stack_num *numbers   = init_stack_num();

    char c = ' ';
    while (c != EOF) {
        // Пропускаем пробелы
        while ((c = fgetc(file)) != EOF && isblank(c))
            ;
        if (c == EOF) continue;
        // Число
        if (isdigit(c)) {
            long long num = c - '0';
            while ((c = fgetc(file)) != EOF && isdigit(c))
                num = num * 10 + (c - '0');
            if (!isdigit(c))
                ungetc(c, file);
            push_num(numbers, num);
        }
        // Оператор или скобка
        else {
            if (c == ')') {
                while (peek_op(operators) != '(') {
                    char op = pop_op(operators);
                    long long b = pop_num(numbers);
                    long long a = pop_num(numbers);
                    push_num(numbers, perform_operation(a, b, op));
                }
                pop_op(operators); // Удаление открывающей скобки
            } else {
                while (c != '(' && !is_empty_op(operators) &&
                       precedence(peek_op(operators)) > precedence(c)) {
                    char op = pop_op(operators);
                    long long b = pop_num(numbers);
                    long long a = pop_num(numbers);
                    push_num(numbers, perform_operation(a, b, op));
                }
                push_op(operators, c);
            }
        }
    }

    while (!is_empty_op(operators)) {
        char op = pop_op(operators);
        long long b = pop_num(numbers);
        long long a = pop_num(numbers);
        push_num(numbers, perform_operation(a, b, op));
    }
    long long ans = (!is_empty_num(numbers) ? pop_num(numbers) : 0);
    destroy_stack_op(operators);
    destroy_stack_num(numbers);
    return ans;
}

int main(void) {
    FILE *file = fopen("input.txt", "r");

    long long res = calculate_expression(file);
    fclose(file);

    file = fopen("output.txt", "w");

    fprintf(file, "%lld", res);
    fclose(file);

    return 0;
}