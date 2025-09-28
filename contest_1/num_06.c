#include <stdio.h>


int main(void)
{

    unsigned N = 0;
    unsigned K;
    unsigned result;
    
    scanf("%u%u", &N, &K);

    result = (N >> K) | (N << (32 - K));

    printf("%u\n", result);

    return 0;
}
