#include <stdio.h>

static inline int max(int a, int b) {return (a > b ? a : b);}
static inline int min(int a, int b) {return (a < b ? a : b);}

int get_median(int a, int b, int c)
{
    int max_3 = max(max(a, b), max(b, c));
    int min_3 = min(min(a, b), min(b, c));
    return (a + b + c) - max_3 - min_3;
}

// №8
// Итерированная медиана
int main(void)
{
    // считываем данные
    int N;
    int ret = scanf("%d", &N);
    if (ret != 1)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    } else if (N % 2 == 0)
    {
        printf("N must be odd.\n");
        return 0;
    } else if (N < 1 || N > 1000)
    {
        printf("N must be in the range from 1 to 1000.\n");
        return 0;
    }
    int array[N];
    for (int i = 0; i < N; i++)
    {
        int ret = scanf("%d", &array[i]);
        if (ret != 1)
        {
            printf("Incorrect data has been entered.\n");
            return 0;
        }
    }
    // подсчёт медианы
    // каждый раз создаём массив короче предыдущего
    int size = N - 2;
    for (int i = 0; i < N / 2; i++, size -= 2)
    {
        int ans[size];
        for (int j = 0; j < size; j++)
        {
            ans[j] = get_median(array[j], array[j+1], array[j+2]);
            array[j] = ans[j];
        }
    }
    printf("%d\n", array[0]);
    return 0;
}