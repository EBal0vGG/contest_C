#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

// length - длина отрезка с фонарями
// left - длина луча слева
// right - длина луча справа
// l_inf - освещена ли самая левая клетка (1: освещен, 0: не освещен)
// *next_l_inf - куда записать статус самой правой клетки
long between_lights(long length, long left, long right, long l_inf, long *next_l_inf)
{
    if (length < 2) return 0;
    // исправление слишком больших left и right
    if (right >= length - 1) right = length - l_inf - 1;
    if (left >= length) left = length - 1;
    *next_l_inf = left > length - 2;
    // самые простые случаи
    if (left == 0) return right;
    if (right == 0) return left;
    // нет пересечения
    if (left + right <= length - 2)
    {
        return left + right;
    } // есть пересечение

    return length - 2 + (right > length - 2) + *next_l_inf;
}

long lighten(long N, long length, long left, long l_inf)
{
    if (N == 0)
    {
        return between_lights(length - 1, left, 0, l_inf, &l_inf);
    }
    long curr;
    int ret = scanf("%ld", &curr);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    if (length == 1)
    {
        return lighten(N - 1, 2, (curr >= 0 ? curr : 0), 0);
    }
    if (curr > 0)
    {
        return between_lights(length, left, 0, l_inf, &l_inf) + lighten(N - 1, 2, curr, l_inf);
    }
    if (curr < 0)
    {
        return between_lights(length, left, -curr, l_inf, &l_inf) + lighten(N - 1, 2, 0, l_inf);
    }
    return lighten(N - 1, length + 1, left, l_inf);
}

int main(void)
{
    long N;
    int ret = scanf("%ld", &N);
    VERIFY_CONTRACT(ret == 1 && N > 0, "Error in the inputted data.\n");
    printf("%ld\n", lighten(N, 1, 0, 0));

    return 0;
}