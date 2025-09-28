#include <stdio.h>

int main(void)
{
    int N;
    scanf("%d", &N);
    int num, result;
    scanf("%d", &num);
    result = num;
    for (int i = 0; i < N - 1; i++)
    {
        scanf("%d", &num);
        result ^= num;
    }
    printf("%d\n", result);
    return 0;
}