#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_LEN 2000

#define UNDEFINED 0      // число не определено
#define PARTLY_DEFINED 1 // число определено частично
#define DEFINED 2        // число определено

// печать ответа в формате A op B = res
void print_A_op_B_res(int A, int B, char op)
{
    int res;
    switch (op)
    {
        case '+':
            res = A + B;
            if (res <= 120000)
            {
                printf("%d + %d = %d\n", A, B, res);
            }
            break;
        case '-':
            res = A - B;
            if (res <= 120000)
            {
                printf("%d - %d = %d\n", A, B, res);
            }
            break;
        case '*':
            res = A * B;
            if (res <= 120000)
            {
                printf("%d * %d = %d\n", A, B, res);
            }
            break;
        case '/':
            if (B == 0) break;
            res = A / B;
            if (res <= 120000)
            {
                printf("%d / %d = %d\n", A, B, res);
            }
            break;
        default:
            break;
    }
}

int is_operation(char op)
{
    char operations[] = "+-*/";
    return (strchr(operations, op) != NULL);
}

int char_to_int (char a)
{
    return a - '0';
}

int main(void)
{
    // сбор данных
    char string[MAX_LEN + 1];
    int ret = scanf("%2000s", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len = strlen(string);
    int num_1 = 0, num_2 = 0;
    int status_a = UNDEFINED;
    int status_b = UNDEFINED;
    char op;
    // обработка строки
    for (int i = 0; i < len; i++)
    {
        // нашли цифру
        if (isdigit(string[i]))
        {
            if (status_a == UNDEFINED || status_a == PARTLY_DEFINED)
            {
                num_1 = num_1 * 10 + char_to_int(string[i]);
                status_a = PARTLY_DEFINED;
            } else
            {
                num_2 = num_2 * 10 + char_to_int(string[i]);
                status_b = PARTLY_DEFINED;
            }
        } else if (status_a == PARTLY_DEFINED && is_operation(string[i]))
        {
            status_a = DEFINED;
            op = string[i];
        } else if (status_b == PARTLY_DEFINED)
        {
            print_A_op_B_res(num_1, num_2, op);
            num_1 = num_2;
            status_a = PARTLY_DEFINED;
            num_2 = 0;
            status_b = UNDEFINED;
            i--;
        } else
        {
            num_1 = 0;
            status_a = UNDEFINED;
            num_2 = 0;
            status_b = UNDEFINED;
        }
    }
    if (status_b == PARTLY_DEFINED)
    {
        print_A_op_B_res(num_1, num_2, op);
    }

    return 0;
}