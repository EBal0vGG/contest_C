#include <stdio.h>


int main(void)
{

    unsigned N, K;
    
    scanf("%u%u", &N, &K);

    printf("%u\n", N & ((1 << K) - 1));

    return 0;
}
