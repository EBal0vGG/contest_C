#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

int N, K, max;

// arr - указатель на заполняемый массив
// size - сколько чисел заполнено
int nested_loop(int *arr, int size) {
    int start, i;
    if (size == K) // выводим массив
    {
        for (int i = 0; i < K; i++)
        {
            printf("%d ", arr[i]);
        }
        printf("\n");
        return 0;
    }
    if (size == 0)
    {
        start = 0;
    } else
    {
        start = arr[size - 1] + 1;
    }
    for (i = start; i <= max; i++)
    {
        arr[size] = i;
        nested_loop(arr, size + 1);
    }
    return 0;
}

// №13
// Вывести все числа от 1 до N в определенном порядке
int main(void)
{
    int ret = scanf("%d %d", &N, &K);
    VERIFY_CONTRACT(ret == 2, "Error in the inputted data.\n");
    VERIFY_CONTRACT(N > 0 && N < 15, "N must be from 1 to 14.\n");
    VERIFY_CONTRACT(K > 0 && K <= N, "K must be from 1 to N.\n");
    max = N - 1;
    int array[K];
    nested_loop(array, 0);
    return 0;
}