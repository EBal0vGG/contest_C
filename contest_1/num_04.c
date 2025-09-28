#include <stdio.h>


int main(void)
{
    int N;  // кол-во считываемых чисел
    scanf("%d", &N);
    // текущ. число / пред. число /
    int num, prev;
    // текущ. длина посл. / макс. длина посл.
    int lenght = 1, max_len = 1;

    scanf("%d", &prev);

    for (int i = 0; i < N - 1; i++)
    {

        scanf("%d", &num);
        // сравнение текущ. с пред.
        if (num > prev)
        {
            lenght += 1;
            max_len = (max_len < lenght ? lenght : max_len);
        } else
            lenght = 1;

        prev = num;

    }

    printf("%d\n", max_len);

    return 0;
}