#include <stdio.h>


int main(void)
{

    unsigned short matrix_A, matrix_AT = 0;

    scanf("%hx", &matrix_A);
    /*
    0 1 2 3  | 0 4 8 12
    5 6 7    | 5 9 13
    10 11    | 10 14
    15       | 15

    0 4 8 12 | 0 1 2 3
    5 9 13   | 5 6 7
    10 14    | 10 11
    15       | 15
    */

    for (int i = 0; i < 4; i++)
    {
        for (int j = i; j < 4; j++)
        {
            matrix_AT |= (matrix_A & (1 << (i * 4 + j))) << ((j * 4 + i) - (i * 4 + j));
            matrix_AT |= (matrix_A & (1 << (j * 4 + i))) >> ((j - i) * 3);
        }
    }

    printf("%04hx\n", matrix_AT);

    return 0;
}
