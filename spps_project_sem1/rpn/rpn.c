#include "rpn.h"

int *stack = NULL;
int capacity = 0;
int top = -1;

void free_stack(void)
{
    free(stack);
    stack = NULL;
    capacity = 0;
    top = -1;
}

int evaluate_rpn(const char *rpn_string) 
{
    char *ptr = (char *)rpn_string;

    while (*ptr) 
    {
        if (isdigit((unsigned char)*ptr) || (*ptr == '-' && isdigit((unsigned char)*(ptr + 1)))) 
            push((int)strtol(ptr, &ptr, 10));
        else 
        {
            if (ispunct((unsigned char)*ptr)) compute(*ptr);
            ptr++;
        }
    }
    return pop();
}

int push(int input)
{
    if (top + 1 >= capacity)
    {
        int new_capacity = (capacity == 0) ? 8 : capacity * 2;
        int *temp = realloc(stack, new_capacity * sizeof *stack);
        if (temp == NULL) return 0;
        stack = temp;
        capacity = new_capacity;
    }
    stack[++top] = input;
    return 1;
}

int pop(void)
{
    if (top < 0) return 0; // fallback
    return stack[top--];
}

int compute(char op)
{
    int operand1 = pop();
    int operand2 = pop();
    switch (op)
    {
        case '+':  push(operand2 + operand1); break;
        case '-':  push(operand2 - operand1); break;
        case '*':  push(operand2 * operand1); break;
        case '/':
            if (operand1 == 0)
            {
                printf("!!Error - division by zero!!\n");
                return 0;
            }
            push(operand2 / operand1); break;
        case '%':
            if (operand1 == 0)
            {
                printf("!!Error - division by zero!!\n");
                return 0;
            }
            push(operand2 % operand1); break;
    }
    return 0;
}
