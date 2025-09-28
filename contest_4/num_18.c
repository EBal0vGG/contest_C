#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_STR_LEN 1000000
#define MAX_LIST_LEN 600000

int get_gcd(int a, int b) // greatest common divisor
{
    // алгоритм Евклида
    while (a && b)
    {
        if (a > b)
        {
            a %= b;
        } else
        {
            b %= a;
        }
    }
    return a | b;
}

int put_by_index(int start, int num, char *monomial)
{
    int i = 0;
    int len_num = floor(log10(num)) + 1;
    for (; i < len_num; i++)
    {
        monomial[start + i] = (char) ((num / pow(10, (len_num - i - 1))) + '0');
        num %= (int) pow(10, (len_num - i - 1));
    }
    return start + i;
}

void get_integral(int coefficient, char character, int pow, char *monomial)
{
    int denominator = pow + 1;
    int gcd = get_gcd(coefficient, denominator);
    coefficient /= gcd;
    denominator /= gcd;
    pow++;
    int i = 0;
    if (coefficient * denominator != 1)
    {
        i = put_by_index(i, coefficient, monomial);
        if (denominator != 1)
        {
            monomial[i++] = '/';
            i = put_by_index(i, denominator, monomial);
        }
        monomial[i++] = '*';
    }
    monomial[i++] = character;
    if (pow != 1)
    {
        monomial[i++] = '^';
        i = put_by_index(i, pow, monomial);
    }
    monomial[i] = '\0';
}

void input_monomial(char *let, int *i_str, int len_str, char *str, char sign, int i_arr, int array[][3])
{
    int coef = 0, coef_done = 0;
    int pow = 0, pow_done = 0;

    do
    {
        if (str[*i_str] == ' ')
        {
            (*i_str)++;
            continue;
        }
        if (isdigit(str[*i_str]))
        {
            if (pow_done == 0 && (coef_done == 0 || coef_done == 1))
            {
                coef = coef * 10 + str[*i_str] - '0';
                coef_done = 1;
            } else
            {
                pow = pow * 10 + str[*i_str] - '0';
            }
            (*i_str)++;
        } else
        {
            if (isalpha(str[*i_str]))
            {
                *let = str[*i_str];
                pow_done = 1;
                if (coef_done == 1)
                {
                    coef_done = 2;
                }
            }
            if (str[*i_str] == '^') pow_done = 2;
            (*i_str)++;
        }
    } while (*i_str < len_str && str[*i_str] != '+' && str[*i_str] != '-');

    array[i_arr][0] = (sign == '+' ? 1 : -1);
    if (coef_done == 0)
    {
        array[i_arr][1] = 1;
    } else
    {
        array[i_arr][1] = coef;
    }
    if (pow_done == 0)
    {
        array[i_arr][2] = 0;
    } else
    {
        array[i_arr][2] = (pow_done == 1 ? 1 : pow);
    }
}

// Компаратор для qsort
int compare(const void *a, const void *b)
{
    // Приводим указатели к нужному типу
    const int *fst = *(const int **)a;
    const int *snd = *(const int **)b;

    // Сравниваем второй элемент
    return snd[2] - fst[2];
}

int main(void)
{
    char string[MAX_STR_LEN + 1];
    int ret = scanf("%1000000[^\n]", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len_string = strlen(string);
    // считать все одночлены в двумерный массив где параметры совпадают с аргументами ф-ции
    // отсортировать по pow и вывести
    int polynomial[MAX_LIST_LEN][3];
    int monomial_index = 0;
    char letter = 'x';
    char sign = '*';
    int i = 0;
    while (i < len_string)
    {
        if (isdigit(string[i]))
        {
            sign = '+';
        } else if (string[i] == '+')
        {
            sign = '+';
            i++;
        } else if (string[i] == '-')
        {
            sign = '-';
            i++;
        } else
        {
            sign = '+';
        }
        input_monomial(&letter, &i, len_string, string, sign, monomial_index, polynomial);
        monomial_index++;
    }
    // Указатели на строки для сортировки
    int *arrayPtrs[monomial_index];
    for (int i = 0; i < monomial_index; i++)
    {
        arrayPtrs[i] = polynomial[i];
    }
    // Сортируем массив с помощью qsort
    qsort(arrayPtrs, monomial_index, sizeof(int *), compare);
    // Выводим отсортированный массив
    int fst_printed = 0;
    for (int i = 0; i < monomial_index; i++)
    {
        char print_string[30];
        if (arrayPtrs[i][1] == 0) continue;
        get_integral(arrayPtrs[i][1], letter, arrayPtrs[i][2], print_string);
        if (fst_printed == 0)
        {
            if (arrayPtrs[i][0] == -1)
            {
                printf("-");
            }
            printf("%s ", print_string);
            fst_printed = 1;
        } else
        {
            printf("%c %s ", (arrayPtrs[i][0] == 1 ? '+' : '-'),  print_string);
        }
    }
    if (fst_printed)
    {
        printf("+ ");
    }
    printf("C\n");

    return 0;
}