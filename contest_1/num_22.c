#include <stdio.h>

#define min(a, b) ((a) > (b) ? (b) : (a))
#define abs(a) ((a) < 0 ? -(a) : a)


int main(void)
{
    int X, Y;
    scanf("%d%d", &X, &Y);
    int result, abs_diff;
    abs_diff = abs(abs(X) - abs(Y));
    result = min(abs(X), abs(Y)) * 2 + abs_diff * 2 - abs_diff % 2;

    printf("%d\n", result);

    return 0;
}