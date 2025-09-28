#include <stdio.h>


int main(void)
{
    unsigned N, result;
    scanf("%u", &N);
    result = N;
    result >>= 24;
    result ^= 0xFFFF;
    result <<= 24;
    result |= (N << 8) >> 8;

    printf("%u\n", result);

    return 0;
}