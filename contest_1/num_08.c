#include <stdio.h>


int main(void)
{

    unsigned N, K;
    // макс. возможное число / предполагаемый ответ
    unsigned max = 0, num;
    
    scanf("%u%u", &N, &K);

    // проверка на слишком больше K
    if (K > 31)
    {
        printf("K must be less than 32.\n");
        return 1;
    }

    for (int i = 0; i < 32 - K + 1; i++)
    {
        // вырезаем K бит с каждой возможной позиции
        num = N;
        num >>= i;
        num &= (1 << K) - 1;

        if (max < num)
            max = num;
    }


    printf("%u\n", max);

    return 0;
}
