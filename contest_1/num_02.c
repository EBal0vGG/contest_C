#include <stdio.h>


int main(void)
{
    int N;  // кол-во считываемых чисел
    scanf("%d", &N);
    // текущ. число / макс. число / счётчик макс.
    int num, max_num, cnt = 1;

    scanf("%d", &max_num);

    for (int i = 0; i < N - 1; i++)
    {

        scanf("%d", &num);
        // сравнение текущ. с макс
        if (num > max_num)
        {
            max_num = num;
            cnt = 1;
        } else if (num == max_num)
            cnt += 1;

    }

    printf("%d\n", cnt);

    return 0;
}