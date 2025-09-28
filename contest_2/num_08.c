#include <stdio.h>

// №8
// Золотая середина
int main(void)
{
    int N;
    scanf("%d", &N);
    if (N > 4000)
    {
        printf("I can process no more than 4000 numbers\n");
        return 0;
    }
    int num_i, array[N];
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &num_i);
        array[i] = num_i;
    }
    int cnt = 0;
    for (int i = 0; i < N - 2; i++)
    {
        for (int j = i + 2; j < N; j += 2)
        {
            int num_K = array[i] + array[j];
            int avg = (num_K % 2 == 0 ? num_K / 2 : 0);
            cnt += array[(i + j) / 2] == avg;
        }
    }
    printf("%d\n", cnt);
    return 0;
}