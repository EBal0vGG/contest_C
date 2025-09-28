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

#define MAX_LEN 100

int is_vowel(char ch)
{
    char vowel[] = "aeiouyAEIOUY";
    return (strchr(vowel, ch) != NULL);
}

int main(void)
{
    // считываем данные
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int vowels[N];
    for (int i = 0; i < N; i++)
    {
        ret = scanf("%d", &vowels[i]);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    }
    char strings[N][MAX_LEN + 1];
    for (int i = 0; i < N; i++)
    {
        ret = scanf(" %100[^\n]s", strings[i]);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    }
    int sizes[N];
    for (int i = 0; i < N; i++)
    {
        sizes[i] = strlen(strings[i]);
    }
    //
    for (int i = 0; i < N; i++)
    {
        int cnt_vow = is_vowel(strings[i][0]);
        for (int let = 1; let < sizes[i]; let++)
        {
            if (is_vowel(strings[i][let]) && !(is_vowel(strings[i][let-1])))
            {
                cnt_vow++;
            }
        }
        if (cnt_vow == vowels[i])
        {
            printf("%s\n", strings[i]);
        }
    }

    return 0;
}

