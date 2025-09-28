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

int main(void)
{
    int K;
    int ret = scanf("%d", &K);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    char string[K + 1];
    ret = scanf(" %[^\n]", string);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int len = strlen(string);
    int need_spaces = 0;
    for (int i = 0; i < len; i++)
    {
        need_spaces += (string[i] == ' ');
    }
    int cnt_places = need_spaces;
    int place[cnt_places];
    need_spaces = K - len + need_spaces;
    int cnt_spaces;
    if (need_spaces % cnt_places == 0)
    {
        cnt_spaces = need_spaces / cnt_places;
        for (int i = 0; i < cnt_places; i++)
        {
            place[i] = cnt_spaces;
        }
    } else
    {
        cnt_spaces = need_spaces / cnt_places + 1;
        int flag = 0;
        for (int i = 0; i < cnt_places; i++)
        {
            if (!flag && need_spaces % (cnt_places - i) == 0)
            {
                cnt_spaces--;
                flag++;
            }
            place[i] = cnt_spaces;
            need_spaces -= cnt_spaces;
        }
    }
    for (int i = 0; i < len; i++)
    {
        if (string[i] != ' ')
        {
            printf("%c", string[i]);
        } else
        {
            int p = 0;
            while (place[p] == 0)
            {
                p++;
            }
            while (place[p])
            {
                printf(" ");
                place[p]--;
            }
        }
    }
    printf("\n");
    return 0;
}