#ifndef RPN_H
#define RPN_H

#define MAX 512

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int evaluate_rpn(const char *rpn_string);
int push(int input);
int compute(char op);
int pop(void);
void free_stack(void);

#endif