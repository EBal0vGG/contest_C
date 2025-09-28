#include <stdio.h>

#define SIZE_ARR 10000

// №2
// Вывести сначала нечетные,
// потом четне в обратном порядке

int main(void)
{
    int array[SIZE_ARR];
    int num_i, i;

    int ret = scanf("%d", &num_i);
    if (ret != 1)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    }
    for (i = 0; num_i; i++)
    {
        if (i == SIZE_ARR)
        {
            printf("I can process no more than 10 000 numbers.\n");
            return 0;
        }
        array[i] = num_i;
        ret = scanf("%d", &num_i);
        if (ret != 1)
        {
            printf("Incorrect data has been entered.\n");
            return 0;
        }
    }
    for (int j = 0; j < i; j += 2)
    {
        printf("%d ", array[j]);
    }
    i -= 1 + (i % 2);
    for (; i > 0; i -= 2)
    {
        printf("%d ", array[i]);
    }
    return 0;
}