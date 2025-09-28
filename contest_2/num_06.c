#include <stdio.h>

// №6
// Найти куб подстановки
int main(void)
{
    int N;
    scanf("%d", &N);
    if (N > 10000)
    {
        printf("I can process no more than 10 000 numbers\n");
        return 0;
    }
    int num, permutation[N];
    // 1 2 3 .. N
    // a b c .. n
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &num);
        permutation[i] = num;
    }
    for (int i = 0; i < N; i++)
    {
        printf("%d ", permutation[permutation[permutation[i] - 1] - 1]);
    }
    return 0;
}