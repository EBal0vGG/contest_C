#include <stdio.h>


int main(void)
{
    int N;  // кол-во считываемых чисел
    scanf("%d", &N);
    // три макс. числа / текущ. число
    int max_0, max_1, max_2, num;


    scanf("%d", &max_0);
    scanf("%d", &max_1);

    if (max_1 > max_0)
    {
        num = max_0;
        max_0 = max_1;
        max_1 = num;
    }

    scanf("%d", &max_2);

    if (max_2 > max_0)
    {
        num = max_2;
        max_2 = max_1;
        max_1 = max_0;
        max_0 = num;

    } else if (max_2 > max_1)
    {
        num = max_1;
        max_1 = max_2;
        max_2 = num;
    }

    for (int i = 0; i < N - 3; i++)
    {

        scanf("%d", &num);
        // сравнение текущ. с max_*
        if (num > max_0)
        {
            max_2 = max_1;
            max_1 = max_0;
            max_0 = num;
        } else if (num > max_1)
        {
            max_2 = max_1;
            max_1 = num;
        } else if (num > max_2)
        {
            max_2 = num;
        }

    }

    printf("%d %d %d\n", max_0, max_1, max_2);

    return 0;
}