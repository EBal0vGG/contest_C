#include <stdio.h>
#include <string.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_LEN 10000

static inline int min(int a, int b) {return (a < b ? a : b);}

int main(void)
{
    char string_1[MAX_LEN + 1];
    char string_2[MAX_LEN + 1];
    scanf("%10000s", string_1);
    scanf("%10000s", string_2);
    int len_1, len_2;
    len_1 = strlen(string_1);
    len_2 = strlen(string_2);

    int max_pref = 0, max_suf = 0;
    for (int i = 1; i <= min(len_1, len_2); i++)
    {
        char pref_1[i+1], suf_1[i+1];
        char pref_2[i+1], suf_2[i+1];
        for (int j = 0; j < i; j++)
        {
            pref_1[j] = string_1[j];
            pref_2[j] = string_2[j];
            suf_1[j] = string_1[len_1 - (i - j)];
            suf_2[j] = string_2[len_2 - (i - j)];
        }
        pref_1[i] = '\0';
        pref_2[i] = '\0';
        suf_1[i] = '\0';
        suf_2[i] = '\0';
        if (strcmp(pref_1, suf_2) == 0) max_pref = i;
        if (strcmp(suf_1, pref_2) == 0) max_suf = i;
    }
    printf("%d %d\n", max_pref, max_suf);


    return 0;
}