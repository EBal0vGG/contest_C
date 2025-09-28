#include <stdio.h>

int recurtion(int i)
{
    if (i <= 3)
    {
        return i;
    }
    if (i % 2 == 1)
    {
        return 2 * recurtion(i + 3);
    }
    return 3 + recurtion(i / 2);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    printf("%d\n", recurtion(n));
    return 0;
}