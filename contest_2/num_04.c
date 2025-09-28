#include <stdio.h>

#define max(a, b) ({int _a = (a), _b = (b); _a > _b ? _a : _b;})

int main(void)
{
    int N, num_i;
    scanf("%d", &N);
    int arr_1[N], arr_2[N];
    for (int i = 0; i < 2 * N; i++)
    {
        scanf("%d", &num_i);
        if (i < N)
        {
            arr_1[i] = num_i;
        } else
        {
            arr_2[i - N] = num_i;
        }
    }
    int result = 0;
    for (int i = 0; i < N; i++)
    {
        result += max(arr_1[i], arr_2[i]);
    }
    printf("%d\n", result);

    return 0;
}