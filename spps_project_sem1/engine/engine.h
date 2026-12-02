#ifndef ENGINE_H
#define ENGINE_H

#define MAX 512

#include <stdio.h>
#include <ctype.h>

void shunting_yard(const char *infix_string, char *rpn_string);
int precedence(char operator_char);

#endif