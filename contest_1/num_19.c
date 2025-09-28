#include <stdio.h>


int main(void)
{

    unsigned int a_11, a_12, a_21, a_22, b_1, b_2;

    scanf("%u%u", &a_11, &a_12);
    scanf("%u%u", &a_21, &a_22);
    scanf("%u%u", &b_1, &b_2);

    unsigned int x_res = 0, y_res = 0;

    // флаг на существование ответа
    int flag;

    for (int i = 0; i < 32; i++)
    {
        flag = 0;
        // рассмотрим 4 случая для каждого бита
        for (int x = 0; x < 2; x++)
        {
            if (flag == 1)
            {
                break;
            }
            for (int y = 0; y < 2; y++)
            {
                if  (
                    (((a_11 & (1 << i)) & (x << i)) ^ ((a_12 & (1 << i)) & (y << i))) == (b_1 & (1 << i)) &&
                    (((a_21 & (1 << i)) & (x << i)) ^ ((a_22 & (1 << i)) & (y << i))) == (b_2 & (1 << i))
                    )
                {
                    flag = 1;
                    x_res |= x << i;
                    y_res |= y << i;
                    break;
                }
            }
        }

        if (flag == 0)
        {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    printf("%u %u\n", x_res, y_res);

    return 0;
}