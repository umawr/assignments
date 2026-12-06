#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "../engine/engine.h"
#include "../rpn/rpn.h"

int main()
{
    char buffer[MAX] = {0};
    char rpn_string[MAX * 2] = {0};
    char mode_choice[8] = {0};

    FILE *input = fopen("input.txt", "r");
    if (input == NULL) // fallback
    {
        perror("Error opening input.txt");
        return 1;
    }

    if (fgets(buffer, sizeof(buffer), input) != NULL)
        buffer[strcspn(buffer, "\r\n")] = '\0';
    else
    {
        printf("Error: input.txt is empty or could not be read.\n");
        fclose(input);
        return 1;
    }
    fclose(input);

    printf("What kind of expression is in input.txt\nr = RPN equation, n = normal (infix) equation\n");
    if (fgets(mode_choice, sizeof(mode_choice), stdin) == NULL)
    {
        printf("Error reading mode choice.\n");
        return 1;
    }

    switch (tolower((unsigned char)mode_choice[0]))
    {
        case 'r':
            strcpy(rpn_string, buffer);
            break;
        case 'n':
            shunting_yard(buffer, rpn_string);
            printf("RPN: %s\n", rpn_string);
            
            break;
        default:
            printf("!!Error - pick r or n!!\n");
            return 1;
    }

    int result = evaluate_rpn(rpn_string);
    printf("Result is %d\n", result);

    FILE *output = fopen("output.txt", "w");
    if (output == NULL) // fallback
    {
        perror("Error opening output.txt");
        free_stack();
        return 1;
    }

    fprintf(output, "RPN is %s\n", rpn_string);
    fprintf(output, "Result of expression is %d\n", result);
    fclose(output);
    printf("Result successfully written to output.txt\n");

    free_stack();
    return 0;
}

