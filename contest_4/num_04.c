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

#define MAX_LEN 255

int main(void)
{
    char string[MAX_LEN + 1];
    int ret = scanf("%255s", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len = strlen(string);
    for (int i = 0; i < len; i++)
    {
        char new_str[len - 1];
        for (int j = 0; j < i; j++)
        {
            new_str[j] = string[j];
        }
        for (int j = i + 1; j < len; j++)
        {
            new_str[j-1] = string[j];
        }
        int even = 0, odd = 0;
        for (int j = 0; j < len; j++)
        {
            if (j % 2 == 0)
            {
                if (new_str[j] == 'A') even++;
            } else
            {
                if (new_str[j] == 'A') odd++;
            }
        }
        if (even == odd)
        {
            printf("%d ", i + 1);
        }
    }
    return 0;
}