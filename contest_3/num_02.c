#include <stdio.h>
#include<math.h>

#define PRIME 1
#define NONPRIME 0

int is_Prime(int num)
{
    if (num == 2)
    {
        return PRIME;
    }
    if (num < 2 || num % 2 == 0)
    {
        return NONPRIME;
    }
    for (int i = 3; i * i <= num; i += 2)
    {
        if (num % i == 0)
        {
            return NONPRIME;
        }
    }
    return PRIME;
}

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    if (ret != 1 || N < 1 ||N > 1000000000)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    }
    while (1)
    {
        if (is_Prime(N))
        {
            printf("%d\n", N);
            break;
        }
        N++;
    }
    return 0;
}