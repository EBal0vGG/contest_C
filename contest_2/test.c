#include <stdio.h>

int main(void)
{
    int cnt = 0;
    for (int i = 0; i < 1000; i++)
    {
        for (int j = 0; j < 1000; j++)
        {
            for (int k = 0; k < 1000; k++)
            {
                cnt += i % 2 + j % 3 + k % 4;
            }
        }
    }
    printf("OK. %d\n", cnt);
    return 0;
}