#include "engine.h"

int operator_top = -1;
char operator_stack[MAX];

void shunting_yard(const char *infix_string, char *rpn_string)
{
    int rpn_length = 0;
    int expecting_number = 1;
    
    // expecting_number is 1 when - its a negative sign
    // expecting_number is 0 when - its an operator

    for (const char *character = infix_string; *character != '\0'; )
    {
        if (isspace((unsigned char)*character)) character++;
        else if (isdigit((unsigned char)*character) ||(expecting_number && *character == '-' && isdigit((unsigned char)*(character + 1))))
        {
            if (*character == '-') rpn_string[rpn_length++] = *character++;
            while (isdigit((unsigned char)*character)) rpn_string[rpn_length++] = *character++;
            rpn_string[rpn_length++] = ' ';
            expecting_number = 0;
        }
        else if (*character == '(')
        {
            operator_stack[++operator_top] = *character++;
            expecting_number = 1;
        }
        else if (*character == ')')
        {
            while (operator_top >= 0 && operator_stack[operator_top] != '(')
            {
                rpn_string[rpn_length++] = operator_stack[operator_top--];
                rpn_string[rpn_length++] = ' ';
            }
            if (operator_top >= 0) operator_top--;
            character++;
            expecting_number = 0;
        }
        else
        {
            while (operator_top >= 0 && precedence(operator_stack[operator_top]) >= precedence(*character))
            {
                rpn_string[rpn_length++] = operator_stack[operator_top--];
                rpn_string[rpn_length++] = ' ';
            }
            operator_stack[++operator_top] = *character++;
            expecting_number = 1;
        }
    }

    while (operator_top >= 0)
    {
        rpn_string[rpn_length++] = operator_stack[operator_top--];
        rpn_string[rpn_length++] = ' ';
    }
    rpn_string[rpn_length] = '\0';
}


int precedence(char operator_char)
{
    if (operator_char == '+' || operator_char == '-') return 1;
    if (operator_char == '*' || operator_char == '/' || operator_char == '%') return 2;
    return 0;
}