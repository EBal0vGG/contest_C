#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_LEN 10000

int is_period(int t, int len, char *str)
{
    for (int i = t; i < len; i++)
    {
        if (str[i] != str[i - t]) return 0;
    }
    return 1;
}

int main(void)
{
    char string[MAX_LEN + 1];
    int ret = scanf("%10000s", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len = strlen(string);
    for (int t = 1; t <= len; t++)
    {
        if (is_period(t, len, string))
        {
            printf("%d ", t);
        }
    }

    return 0;
}