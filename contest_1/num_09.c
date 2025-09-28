#include <stdio.h>


int main(void)
{

    unsigned N, ans = 0;
    
    scanf("%u", &N);

    while (N)
    {
        ans += N % 2;
        N /= 2;
    }
    printf("%u\n", ans);

    return 0;
}
