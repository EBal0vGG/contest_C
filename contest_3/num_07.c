#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

double get_S(int x1, int y1, int x2, int y2, int x3, int y3)
{
    double s = (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0;
    return (s >= 0 ? s : -s);
}

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int X[N], Y[N];
    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &X[i], &Y[i]);
    }
    double max_S = 0.0, S;
    for (int i = 0; i < N - 2; i++)
    {
        for (int j = i + 1; j < N - 1; j++)
        {
            for (int k = j + 1; k < N; k++)
            {
                S = get_S(X[i], Y[i], X[j], Y[j], X[k], Y[k]);
                if (S > max_S)
                {
                    max_S = S;
                }
            }
        }
    }
    printf("%.6lf\n", max_S);

    return 0;
}