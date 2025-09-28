#include <stdio.h>


int main(void)
{
    int N;  // кол-во считываемых чисел
    scanf("%d", &N);
    // текущ. число / макс. число / мин. число
    int num, max_num, min_num;

    scanf("%d", &max_num);
    min_num = max_num;

    for (int i = 0; i < N - 1; i++)
    {
        scanf("%d", &num);
        // сравнение текущ. с макс. и мин.
        if (num > max_num)
            max_num = num;
        else if (num < min_num)
            min_num = num;

    }

    printf("%d\n", max_num - min_num);

    return 0;
}