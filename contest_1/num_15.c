#include <stdio.h>

// Функция для вычисления ориентированного псевдоскалярного произведения двух векторов
int cross_product(int x1, int y1, int x2, int y2)
{
    return x1 * y2 - y1 * x2;
}

int main(void)
{
    int n;
    scanf("%d", &n); // Считывание количества вершин

    int prev_x = 0, prev_y = 0; // Координаты предыдущей точки
    int curr_x = 0, curr_y = 0; // Координаты текущей точки
    int next_x = 0, next_y = 0; // Координаты следующей точки

    // Читаем первую точку
    scanf("%d%d", &prev_x, &prev_y);

    // Читаем вторую точку
    scanf("%d%d", &curr_x, &curr_y);

    int first_sign = 0; // Знак первого векторного произведения
    int is_convex = 1; // Флаг выпуклости

    for (int i = 2; i < n; ++i)
    {
        // Читаем следующую точку
        scanf("%d%d", &next_x, &next_y);

        // Вычисляем векторное произведение
        int cp = cross_product(curr_x - prev_x, curr_y - prev_y, next_x - curr_x, next_y - curr_y);

        // Определяем знак векторного произведения
        int sign = (cp > 0) - (cp < 0);

        // Запоминаем первый знак
        if (first_sign == 0)
        {
            first_sign = sign;
        }

        // Проверяем, совпадает ли текущий знак с первым
        if (sign != first_sign)
        {
            is_convex = 0;
            break;
        }

        // Обновляем предыдущие и текущие точки
        prev_x = curr_x;
        prev_y = curr_y;
        curr_x = next_x;
        curr_y = next_y;
    }

    // Закрываем цикл, проверяя последнюю тройку точек
    int last_cp = cross_product(curr_x - prev_x, curr_y - prev_y, prev_x - curr_x + next_x, prev_y - curr_y + next_y);
    int last_sign = (last_cp > 0) - (last_cp < 0);
    if (last_sign != first_sign)
    {
        is_convex = 0;
    }

    // Выводим результат
    if (is_convex)
    {
        printf("Yes\n");
    } else
    {
        printf("No\n");
    }

    return 0;
}