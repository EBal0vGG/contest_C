#include <stdio.h>
#include <string.h>

// №7
// Является ли перестановкой
// Да - если нет повторений и все числа не больше N
// Нет - иначе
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
    memset(permutation, 0, N * sizeof(int));
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &num);
        if (num <= N && num > 0 && permutation[num - 1] == 0)
        {
            permutation[num - 1] = num;
        } else
        {
            printf("No\n");
            return 0;
        }
    }
    printf("Yes\n");
    return 0;
}