#include <stdio.h>


int main(void)
{

    double X;
    int N;
    scanf("%lf", &X);
    scanf("%d", &N);

    int pow = 1;
    double sin_x = 0.0, summ;
    // sin(x) = x - x^3/3! + x^5/5! - x^7/7! + ...
    for (int i = 0; i < N; i++)
    {

        summ = 1.0;
        summ *= X*X/j/j;

        sin_x += ( i % 2 ? -1 : 1 ) * summ;
        pow += 2;
    }

    printf("%.6lf\n", sin_x);
    return 0;
}