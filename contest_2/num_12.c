#include <stdio.h>

#define NO_ANS -1

#define min(a, b) ({double _a = (a), _b = (b); (_a < _b ? _a : _b);})
#define max(a, b) ({double _a = (a), _b = (b); (_a > _b ? _a : _b);})

// №12
// Столбики на шахматной доске
int main(void)
{
    int chessboard[8][8], num_i;
    int control_mistake[16] = {};
    for (int i = 0; i < 16; i++)
    {
        scanf("%d", &num_i);
        for (int j = 0; j < 8; j++)
        {
            if (i < 8) // для первых восьми чисел заполняем строки
            {
                chessboard[i][j] = num_i;
                control_mistake[i] = num_i;
            } else // для i [8;15] заполняем столбцы
            {
                control_mistake[i] = num_i;
                if (num_i < chessboard[j][i-8])
                {
                    chessboard[j][i-8] = num_i;
                }
            }
        }
    }
    // проверка на наличие ошибки
    int max_row, max_colm;
    for (int i = 0; i < 8; i++)
    {
        max_row = 0;
        max_colm = 0;
        for (int j = 0; j < 8; j++)
        {
            if (chessboard[i][j] > max_row)
                max_row = chessboard[i][j];
            if (chessboard[j][i] > max_colm)
                max_colm = chessboard[j][i];
        }
        if (max_row != control_mistake[i] || max_colm != control_mistake[i+8])
        {
            printf("%d\n", NO_ANS);
            return 0;
        }

    }
    // подсчёт ответа
    int result = 0;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            result += chessboard[i][j];
        }
    }
    printf("%d\n", result);
    return 0;
}