#include <stdio.h>

#define MAX(a, b) ((a) < (b) ? (b) : (a))


int main(void)
{

    long int N, num;
    scanf("%ld", &N);
    // положительные макс. / мин.
    long int positive_0 = -1, positive_1 = -1;
    // отрицательные мин. / макс.
    long int negative_0 = 1, negative_1 = 1;
    // количество нулей
    int cnt_null = 0;
    // определение максимальных / минимальных эл-в
    // наличие нулей
    for (int i = 0; i < N; i++)
    {

        scanf("%ld", &num);

        if (num > 0)
        {
            if (positive_0 < num)
            {
                positive_1 = positive_0;
                positive_0 = num;
            } else if (positive_1 < num)
            {
                positive_1 = num;
            }
        } else if (num < 0)
        {
            if (negative_0 > num)
            {
                negative_1 = negative_0;
                negative_0 = num;
            } else if (negative_1 > num)
            {
                negative_1 = num;
            }
        } else
            cnt_null += 1;

    }

    // положитеьных нет
    if (positive_0 == -1)
    {
        // отрицательных нет
        if (negative_0 == 1)
        {
            // нет нулей
            if (cnt_null < 1)
            {
                printf("NO NUMS\n");
            // ввели только нули
            } else
            {
                printf("0 0\n");
            }
        // отрицательное одно
        } else if (negative_1 == 1)
        {
            // нет нулей
            if (cnt_null < 1)
            {
                printf("NO NUMS\n");
            // есть нули
            } else
                printf("%ld 0\n", negative_0);
        // отрицательных два
        } else
        {
            printf("%ld %ld\n", negative_0, negative_1);
        }
    // положительное одно
    } else if (positive_1 == -1)
    {
        // отрицательных нет
        if (negative_0 == 1)
        {
            // нет нулей
            if (cnt_null < 1)
            {
                printf("NO NUMS\n");
            // один ноль
            } else if (cnt_null == 1)
            {
                printf("0 %ld\n", positive_0);
            // нулей больше
            } else
            {
                printf("0 0\n");
            }
        // отрицательное одно
        } else if (negative_1 == 1)
        {
            // нет нулей
            if (cnt_null < 1)
            {
                printf("%ld %ld\n", negative_0, positive_0);
            // есть нули
            } else
                printf("%ld 0\n", negative_0);
        // отрицательных два
        } else
        {
            printf("%ld %ld\n", negative_0, negative_1);
        }
    // положительных два
    } else
        // отрицательных не больше одного
        if (negative_1 == 1)
        {
            printf("%ld %ld\n", positive_1, positive_0);
        // отрицательных два
        } else
        {
            if (negative_0 * negative_1 >= positive_0 * positive_1)
            {
                printf("%ld %ld\n", negative_0, negative_1);
            } else
            {
                printf("%ld %ld\n", positive_1, positive_0);
            }
        }

    return 0;


}