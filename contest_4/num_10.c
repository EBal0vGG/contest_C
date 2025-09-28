#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000000

void concatenation(char *res, char *str_1, int size_1, char *str_2, int size_2)
{
    int i = 0;
    for (; i < size_1; i++)
    {
        res[i] = str_1[i];
    }
    res[i] = ' ';
    for (int j = 0; j < size_2; j++)
    {
        res[j + size_1 + 1] = str_2[j];
    }
    res[size_1 + size_2 + 1] = '\0';
}

void prefix_function(int *pi, char *str, int size)
{
    int j = 0, i = 1;
    while (i < size)
    {
        if (str[j] == str[i])
        {
            pi[i] = j + 1;
            i++;
            j++;
        } else
        {
            if (j == 0)
            {
                pi[i] = 0;
                i++;
            } else
            {
                j = pi[j-1];
            }
        }
    }
}

int main(void)
{
    char fst_str[MAX_LEN + 1];
    char snd_str[MAX_LEN + 1];
    int ret, num;
    scanf("%1000000s%n", fst_str, &num);
    if (num == 0)
    {
        printf("0 0\n");
        return 0;
    }
    scanf("%1000000s%n", snd_str, &num);
    if (num == 0)
    {
        printf("0 0\n");
        return 0;
    }
    int len_1, len_2;
    len_1 = strlen(fst_str);
    len_2 = strlen(snd_str);

    int pi[len_1 + len_2 + 1];
    pi[0] = 0;
    char string[len_1 + len_2 + 2];

    concatenation(string, fst_str, len_1, snd_str, len_2);
    prefix_function(pi, string, len_1 + len_2 + 1);
    printf("%d ", pi[len_1 + len_2]);

    concatenation(string, snd_str, len_2, fst_str, len_1);
    prefix_function(pi, string, len_1 + len_2 + 1);
    printf("%d\n", pi[len_1 + len_2]);

    return 0;
}