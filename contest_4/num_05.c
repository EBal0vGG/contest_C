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

#define MAX_LEN 80

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    char string[MAX_LEN + 1];
    ret = scanf("%80s", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len = strlen(string);
    int left = N % len;
    for (int i = left; i < len; i++)
    {
        printf("%c", string[i]);
    }
    for (int i = 0; i < left; i++)
    {
        printf("%c", string[i]);
    }
    printf("\n");
    return 0;
}