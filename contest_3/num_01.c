#include <stdio.h>

int gcd(int a, int b)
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

int main(void)
{
    unsigned fst, snd, trd, fth;
    int ret = scanf("%u %u %u %u", &fst, &snd, &trd, &fth);
    if (ret != 4 || fst < 1 || snd < 1 || trd < 1 || fth < 1)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    }
    printf("%d\n", gcd(gcd(fst, snd), gcd(trd, fth)));
    return 0;
}