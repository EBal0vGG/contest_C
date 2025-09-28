#include <stdio.h>

int polynomial(int *ai, int size, int xj)
{
    int result = 0, xn = 1;
    for (int i = 0; i < size; i++)
    {
        result += ai[i] * xn;
        xn *= xj;
    }
    return result;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    int ai[n], num_i;
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &num_i);
        ai[i] = num_i;
    }
    int m;
    scanf("%d", &m);
    int arr_X[m];
    for (int i = 0; i < m; i++)
    {
        scanf("%d", &num_i);
        arr_X[i] = num_i;
    }
    for (int j = m - 1; j >= 0; j--)
    {
        printf("%d ", polynomial(ai, n, arr_X[j]));
    }
    return 0;
}