#include <stdio.h>
#include <math.h>

// Degrees_per_radian
#define D_P_R 57.297

int main(void)
{

    // стороны большого
    long double max_big, min_big;
    // стороны маленького
    long double max_small, min_small;
    // свободная переменная
    long double num;

    scanf("%Lf%Lf%Lf%Lf", &max_big, &min_big, &max_small, &min_small);

    if (max_big < min_big)
    {
        num = max_big;
        max_big = min_big;
        min_big = num;
    }

    if (max_small < min_small)
    {
        num = max_small;
        max_small = min_small;
        min_small = num;
    }

    // отдельная проверка для градуса 0
    if (max_big >= max_small && min_big >= min_small)
    {
        printf("YES\n");
        return 0;
    }

    int flag = 0;

    for (long double angle = 0.0; angle <= 900; angle++)
    {

        if ( (min_small * cos((angle / 10) / D_P_R) +
              max_small * cos(((900 - angle) / 10) / D_P_R)) <= min_big &&
             (min_small * sin((angle / 10) / D_P_R) +
              max_small * sin(((900 - angle) / 10) / D_P_R)) <= max_big )
        {
            flag = 1;
            break;
        }

    }

    if (flag == 1)
    {
        printf("YES\n");
    } else
    {
        printf("NO\n");
    }


    return 0;
}