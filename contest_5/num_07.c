#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

int new_compare(const char *str1, const char *str2)
{
    while (*str1 && *str2)
    {
        if (*str1 >= 'a' && *str1 <= 'z' && *str2 >= 'A' && *str2 <= 'Z') return -1;
        if (*str2 >= 'a' && *str2 <= 'z' && *str1 >= 'A' && *str1 <= 'Z') return 1;
        if (*str1 != *str2) return (*str1 < *str2) ? -1 : 1;
        str1++;
        str2++;
    }

    return (*str1 ? 1 : (*str2 ? -1 : 0));
}

int compare(const void *a, const void *b)
{
    const char *str_1 = *(const char **) a;
    const char *str_2 = *(const char **) b;

    return new_compare(str_1, str_2);
}

int main(void)
{
    int N;
    int ret = scanf("%d\n", &N);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    char *strings[N];

    for (int i = 0; i < N; i++)
    {
        char let;
        int size = 0;
        int start = 2;
        strings[i] = (char *) malloc(start * sizeof(char));
        scanf("%c", &let);
        while (let != '\n')
        {
            strings[i][size] = let;
            size++;
            if (size == start - 1)
            {
                char *new_ptr = (char *) realloc(strings[i], start * 2 * sizeof(char));
                start *= 2;
                strings[i] = new_ptr;
            }
            scanf("%c", &let);
        }
        strings[i][size] = '\0';
    }

    qsort(strings, N, sizeof(char *), compare);

    for (int i = 0; i < N; i++)
    {
        printf("%s\n", strings[i]);
        free(strings[i]);
    }

    return 0;
}