#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <assert.h>

bool double_equal(double first, double second, double epsilon)
{
    return fabs(first - second) < epsilon;
}

#define NO_ROOTS  0
#define ONE_ROOT  1
#define TWO_ROOTS 2
#define INF_ROOTS 3

#define EPSILON 1.0e-9

#define min(a, b) ({double _a = (a), _b = (b); (_a < _b ? _a : _b);})
#define max(a, b) ({double _a = (a), _b = (b); (_a > _b ? _a : _b);})

unsigned get_time(double a, double b, double c, double *x)
{
    assert(x != NULL);

    if (double_equal(a, 0.0, EPSILON))
    {
        if (double_equal(b, 0.0, EPSILON))
        {
            if (double_equal(c, 0.0, EPSILON))
            {
                return INF_ROOTS;
            }
            return NO_ROOTS;
        }
        *x = -c / b;
        return ONE_ROOT;
    }
    double D = b*b - 4*a*c;
    if (D < 0)
    {
        return NO_ROOTS;
    }
    else if (double_equal(D, 0.0, EPSILON))
    {
        *x = -b / 2.0 / a;
        return ONE_ROOT;
    }
    else
    {
        double sqrtD = sqrt(D);
        double x0 = (-b - sqrtD) / 2.0 / a, x1 = (-b + sqrtD) / 2.0 / a;
        // если меньший корень отрицательный, вернем больший
        // если меньший корень положительный, вернем меньший
        *x = (min(x0, x1) < 0 ? max(x0, x1) : min(x0, x1));
        return TWO_ROOTS;
    }
}

int main(void)
{
    // запись данных
    int N;
    scanf("%d", &N);
    if (N <= 0)
    {
        printf("N must be positive.\n");
    }
    double distance[N], num_i;
    for (int i = 0; i < N; i++)
    {
        scanf("%lf", &num_i);
        distance[i] = num_i;
    }
    double acceleration[N];
    for (int i = 0; i < N; i++)
    {
        scanf("%lf", &num_i);
        acceleration[i] = num_i;
    }
    // вычисление времени по формуле
    // distanse = curr_speed * time + (acceleration * time^2) / 2
    double time_result = 0.0, curr_speed = 0.0;
    double time;
    unsigned num_roots;
    for (int i = 0; i < N; i++)
    {
        num_roots = get_time(acceleration[i] / 2, curr_speed, -distance[i], &time);
        switch (num_roots)
        {
            case NO_ROOTS:
            {
                printf("Error in the inputted data.\n");
                return 0;
            }
            case ONE_ROOT:
            case TWO_ROOTS:
            {
                if (time < 0)
                {
                    printf("Error in the inputted data.\n");
                    return 0;
                }
                time_result += time;
                break;
            }
            case INF_ROOTS:
            {
                printf("Error in the inputted data.\n");
                return 0;
            }
            default:
                break;
        }
        curr_speed += acceleration[i] * time;
    }
    printf("%.4lf\n", time_result);
    return 0;
}