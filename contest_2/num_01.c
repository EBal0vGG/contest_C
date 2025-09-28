#include <stdio.h>

#define SIZE_ARR 10000

// №1
// Вывести числа в обратном порядке

int main(void)
{
    int array[SIZE_ARR];
    int num_i, i;

    for (i = 0; (scanf("%d", &num_i), num_i); i++)
    {
        if (i == SIZE_ARR)
        {
            printf("I can process no more than 10 000 numbers\n");
            return 0;
        }
        array[i] = num_i;
    }
    for (--i; i >= 0; i--)
    {
        printf("%d ", array[i]);
    }
    return 0;
}