#include <stdio.h>

int reverse(int i)
{
    int num;
    int ret = scanf("%d", &num);
    if (ret != 1)
    {
        printf("Incorrect data has been entered.\n");
        return 0;
    }
    if (num == 0)
    {
        return 0;
    }
    if (i % 2 == 1)
    {
        printf("%d ", num);
        reverse(i + 1);
    } else
    {
        reverse(i + 1);
        printf("%d ", num);
    }
    return 0;
}

int main(void)
{
    reverse(1);

    return 0;
}