#include <stdio.h>
#include <math.h>
#include <limits.h>

unsigned f(unsigned x)
{
    long long s = 0;
    unsigned i;
    for (i = 0; s <= x; i++) {
        s += 2 * i + 1;
        printf("%lld\n", s);
    }
    return x * (i - 1);
}

// f(g(x)) = x
// f(x) = x * (i - 1)
// f(g(x)) = g(x) * (i - 1)
// g(x) * (i - 1) = x
// g(x) = x / (i - 1)
unsigned g(unsigned x)
{
    for (unsigned i = 1; i <= sqrt(x) + 1; i++)
    {
        if (x % i == 0)
        {
            if (f(x / i) == x)
            {
                return x / i;
            }
            if (f(i) == x)
            {
                return i;
            }
        }
    }
    return 0;
}

void div(unsigned n)
{
    for (unsigned i = 1; i <= sqrt(n) + 1; i++)
    {
        if (n % i == 0)
        {
            printf("%u %u\n", i, n / i);
        }
    }
}


int main(void)
{
    unsigned x;
    // scanf("%u", &x);
    // printf("%u\n", g(x));
    // div(x);
    printf("%u\n", f(22253377));
    // printf("%u\n", f(193));


    return 0;
}