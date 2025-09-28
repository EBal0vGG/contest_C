#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

int is_prime(int n)
{
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    int limit = (int) sqrt(n);
    for (int i = 3; i <= limit; i += 2)
    {
        if (n % i == 0) return 0;
    }
    return 1;
}

int get_hyperprime(int need_len, int curr_len, int num)
{
    if (curr_len == need_len)
    {
        printf("%d ", num);
        return 0;
    }
    int new_num;
    for (int i = 1; i <= 9; i += 2)
    {
        new_num = num * 10 + i;
        if (is_prime(new_num))
        {
            get_hyperprime(need_len, curr_len + 1, new_num);
        }
    }
    return 0;
}

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1 && N >= 1 && N <= 9, "Error in the inputted data.\n");
    // простые числа длины 1
    int prime_arr[] = {2, 3, 5, 7};
    for (int i = 0; i < 4; i++)
    {
        if (N == 1) // для N = 1 просто выводим ответ (так проще)
        {
            printf("%d ", prime_arr[i]);
            continue;
        }
        get_hyperprime(N, 1, prime_arr[i]); // для других N рекурсивно создаём новые числа
    }

    return 0;
}