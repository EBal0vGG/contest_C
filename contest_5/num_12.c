#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define EPSILON 1.0e-9

int double_zero(double d, double epsilon)
{
    return fabs(d) < epsilon;
}

void Gauss(int N, double **mat, double *ans)
{
    for (int i = 0; i < N; i++)
    {
        // поиск строки с макс ведущим элементом
        int max_row = i;
        for (int j = i + 1; j < N; j++)
        {
            max_row = (fabs(mat[j][i]) > fabs(mat[max_row][i]) ? j : max_row);
        }
        // swap текущей и макс строк
        for (int j = i; j <= N; j++)
        {
            double tmp = mat[i][j];
            mat[i][j] = mat[max_row][j];
            mat[max_row][j] = tmp;
        }
        // зануляем элементы ниже
        for (int j = i + 1; j < N; j++)
        {
            double need_coef = (!double_zero(mat[i][i], EPSILON) ? mat[j][i] / mat[i][i] : 0.0);
            for (int k = i; k <= N; k++)
            {
                mat[j][k] -= need_coef * mat[i][k];
            }
        }
    }
    // получив верхнетреугольную матрицу,
    // идем снизу вверх и вычисляем результат,
    // подставляя уже известные значения
    for (int i = N - 1; i >= 0; i--)
    {
        ans[i] = mat[i][N];
        for (int j = i + 1; j < N; j++)
        {
            ans[i] -= mat[i][j] * ans[j];
        }
        ans[i] /= mat[i][i];
    }
}

int main(void) {
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1 && N <= 500, "Error in the inputted data.\n");

    double **matrix_Axb = (double **) malloc(N * sizeof(double *));
    double *ans = (double *) malloc(N * sizeof(double));

    for (int i = 0; i < N; i++)
    {
        double *row = (double *) malloc((N + 1) * sizeof(double));
        if (row != NULL)
        {
            matrix_Axb[i] = row;
        } else
        {
            printf("Memory allocation error.\n");
            return 1;
        }
        for (int j = 0; j <= N; j++)
        {
            ret = scanf("%lf", &matrix_Axb[i][j]);
            VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
        }
    }

    Gauss(N, matrix_Axb, ans);

    for (int i = 0; i < N; i++)
    {
        int xi;
        // процесс округления
        // достаточно положительное увеличить на 0.5
        // отричательное уменьшить на 0.5
        xi = (int) (ans[i] > 0.0 ? ans[i] + 0.5 : ans[i] - 0.5);
        printf("%d\n", xi);
    }

    for (int i = 0; i < N; i++)
    {
        free(matrix_Axb[i]);
    }
    free(matrix_Axb);
    free(ans);

    return 0;
}