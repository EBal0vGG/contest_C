#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXN 500

void gauss_solve(int n, double matrix[MAXN][MAXN + 1], double solution[MAXN]) {
    for (int i = 0; i < n; i++) {
        // Ищем строчку с максимальным по модулю элементом в столбце
        int max_row = i;
        for (int k = i + 1; k < n; k++) {
            if (fabs(matrix[k][i]) > fabs(matrix[max_row][i])) {
                max_row = k;
            }
        }

        // Меняем текущую строку с максимальной
        // Т.к мы зануляем элементы, то для iой строки первые i символов 0.
        // Их можно не копировать
        for (int k = i; k <= n; k++) {
            double temp = matrix[i][k];
            matrix[i][k] = matrix[max_row][k];
            matrix[max_row][k] = temp;
        }

        // Вычитаем строку из строк ниже
        for (int k = i + 1; k < n; k++) {
            double factor = matrix[k][i] / matrix[i][i];
            // Компилятор не даёт провести сравнение с нулем, так что смотрим не поделили ли мы на 0
            if (isnan(factor)) {
                // Если все-таки поделили, значит нашли 0 элемент. С ним ничего не делаем
                factor = 0;
            }
            for (int j = i; j <= n; j++) {
                matrix[k][j] -= factor * matrix[i][j];
            }
        }
    }
    // На жанном этапе получили верхнетреугольную матрицу
    // Будем идти снизу вверх, "подставляя" x'сы
    // Из последнего знаем x_n, подставим его в n - 1 строку и т.д
    for (int i = n - 1; i >= 0; i--) {
        solution[i] = matrix[i][n];
        for (int j = i + 1; j < n; j++) {
            solution[i] -= matrix[i][j] * solution[j];
        }
        solution[i] /= matrix[i][i];
    }
}

int main(void) {
    int n;
    double matrix[MAXN][MAXN + 1];
    // Столбец - решение
    double solution[MAXN];

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= n; j++) {
            scanf("%lf", &matrix[i][j]);
        }
    }

    gauss_solve(n, matrix, solution);

    for (int i = 0; i < n; i++) {
        // Стандартный каст к инту просто откидывает знаки после запятой, а мы хотим окргулить
        // Поэтому добавим 0.5 к положительному числу или -0.5 к отрицательному
        // Получили округление к ближайшему целому числу, что и хотели
        printf("%d\n", (int) (solution[i] > 0 ? solution[i] + 0.5 : solution[i] - 0.5));
    }

    return 0;
}