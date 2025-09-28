#include <stdio.h>
#include <math.h>

// №5
// Есть ли общие точки у шаров
int main(void)
{
    int N;
    scanf("%d", &N);
    if (N > 100)
    {
        printf("I can only work with a hundred balls.\n");
        return 0;
    }
    double value, ball_arr[N][4];
    // заполнение массива
    // первый индекс - номер шара
    // второй индекс - параметры шара (координаты центра и радиус)
    for (int ball = 0; ball < N; ball++)
    {
        for (int i = 0; i < 4; i++)
        {
            scanf("%lf", &value);
            if (i == 3 && value < 0)
            {
                printf("The radius must be positive.\n");
                return 0;
            }
            ball_arr[ball][i] = value;
        }
    }
    // перебор всех шаров попарно
    for (int fst_b = 0; fst_b < N - 1; fst_b++)
    {
        for (int snd_b = fst_b + 1; snd_b < N; snd_b++)
        {
            double distance =   sqrt(
                                pow(ball_arr[fst_b][0] - ball_arr[snd_b][0], 2) +
                                pow(ball_arr[fst_b][1] - ball_arr[snd_b][1], 2) +
                                pow(ball_arr[fst_b][2] - ball_arr[snd_b][2], 2)
                                );
            double R_sum = ball_arr[fst_b][3] + ball_arr[snd_b][3];

            if (distance <= R_sum)
            {
                printf("YES\n");
                return 0;
            }
        }
    }
    printf("NO\n");
    return 0;
}
