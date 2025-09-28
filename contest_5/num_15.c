#include <stdio.h>
#include <string.h>

#define MAX_LEN 200

static inline int max(int a, int b)
{
    return (a > b ? a : b);
}

static inline int min(int a, int b)
{
    return (a < b ? a : b);
}

int max_3(int a, int b, int c)
{
    return (max(a, b) > max(b, c) ? max(a, b) : max(b, c));
}

int min_3(int a, int b, int c)
{
    return (min(a, b) < min(b, c) ? min(a, b) : min(b, c));
}

/*
void change_questions(int fst, int snd, int trd)
{
    int cnt_q = (fst == -1) + (snd == -1) + (trd == -1);
    switch (cnt_q)
    {
        case 1:
            if (trd == -1)
            {
                trd = (fst + snd > 10 / 10);
            } else if (fst == -1)
            {
                fst = (trd - snd < 0 ? trd + 10 - snd : trd - snd);
            } else if (snd == -1)
            {
                snd = (trd - fst < 0 ? trd + 10 - fst : trd - fst);
            }
    }
}
*/

int is_correct(char *line, int len, int ps, int es)
{
    int fst = 0, snd = 0, trd = 0;
    for (int i = 0; i < ps; i++)
    {
        fst = fst * 10 + (line[i] - '0');
    }
    for (int i = ps + 1; i < es; i++)
    {
        snd = snd * 10 + (line[i] - '0');
    }
    for (int i = es + 1; i < len; i++)
    {
        trd = trd * 10 + (line[i] - '0');
    }
    return fst + snd == trd;
}

int main(void)
{
    char string[MAX_LEN + 1];
    scanf("%s", string);
    int str_len = strlen(string);
    int plus_sign = 0, equal_sign = 0;
    for (int i = 0; i < str_len; i++)
    {
        if (string[i] == '+')
            plus_sign = i;
        if (string[i] == '=')
            equal_sign = i;
    }

    /*
    char new_line[str_len + 1];
    strcpy(new_line, string);

    while (1)
    {
        if (new_line[plus_sign] == '?' || new_line[equal_sign] == '?' || new_line[equal_sign] == '?')
    }
    */

    printf("%d\n", is_correct(string, str_len, plus_sign, equal_sign));

    return 0;
}