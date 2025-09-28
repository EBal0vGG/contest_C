#include <stdio.h>


int main(void)
{
    // абсциссы вершин
    double x_1, x_2, x_3;
    // ординаты вершин
    double y_1, y_2, y_3;
    // координаты медианы
    double x_M, y_M;

    scanf("%lf %lf", &x_1, &y_1);
    scanf("%lf %lf", &x_2, &y_2);
    scanf("%lf %lf", &x_3, &y_3);

    x_M = (x_1 + x_2 + x_3) / 3;
    y_M = (y_1 + y_2 + y_3) / 3;

    printf("%.4lf %.4lf\n", x_M, y_M);

    return 0;
}