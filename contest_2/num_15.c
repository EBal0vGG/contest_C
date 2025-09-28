#include <stdio.h>

int main(void) {
    // считываем данные, проверяя их на корректность
    int N;
    int ret = scanf("%d", &N);
    if (ret != 1)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    } else if (N < 1 || N > 1500000)
    {
        printf("N must be in the range from 1 to 1 500 000.\n");
        return 0;
    }
    int arr[N], num_i, XOR = 0;
    for (int i = 0; i < N; i++)
    {
        int ret = scanf("%d", &num_i);
        if (ret != 1)
        {
            printf("Incorrect data has been entered.\n");
            return 0;
        }
        arr[i] = num_i;
        XOR ^= num_i;
    }
    // ищем первый попавшийся ненулевой бит
    int XOR_1 = 0, XOR_2 = 0;
    for (int i = 0; i < 32; i++)
    {
        if ((XOR & (1 << i)) != 0)
        {
            for (int j = 0; j < N; j++)
            {
                if ((arr[j] & (1 << i)) != 0)
                {
                    XOR_1 ^= arr[j];
                } else
                {
                    XOR_2 ^= arr[j];
                }
            }
            break;
        }
    }
    if (XOR_1 < XOR_2)
    {
        printf("%d %d\n", XOR_1, XOR_2);
    } else
    {
        printf("%d %d\n", XOR_2, XOR_1);
    }
    return 0;
}