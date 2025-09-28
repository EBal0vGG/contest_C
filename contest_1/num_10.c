#include <stdio.h>


int main(void)
{

    unsigned res, num;

    scanf("%u", &res);
    for (int i = 1; i < 4; i++)
    {
        scanf("%u", &num);
        num <<= 8 * i;
        res |= num;
    }

    printf("%u\n", res);

    return 0;
}
