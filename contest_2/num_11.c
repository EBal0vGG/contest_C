#include <stdio.h>
#include <string.h>

int convert(char a)
{
    char abc[8] = {'h', 'g', 'f', 'e', 'd', 'c', 'b', 'a'};
    for (int i = 0; i < 8; i++)
        if (a == abc[i]) return i;
    return -1;
}

int main(void)
{
    char mas[128];
    scanf("%s", mas);
    
    int doska[8][8];
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            doska[i][j] = 0;

    int i = 0;
    while (i + 1 < strlen(mas))
    {
        int x, y;
        y = convert(mas[i]);
        x = mas[i + 1] - '0' - 1;

        doska[x][y] = 1;

        if (y < 7) doska[x][y + 1] = 1;
        if (y > 0) doska[x][y - 1] = 1;
        if (x > 0) doska[x - 1][y] = 1;
        if (x < 7) doska[x + 1][y] = 1;
        if (y - 1 >= 0 && x + 1 <= 7) doska[x + 1][y - 1] = 1;
        if (x - 1 >= 0 && y + 1 <= 7) doska[x - 1][y + 1] = 1;
        if (x - 1 >= 0 && y - 1 >= 0) doska[x - 1][y - 1] = 1;
        if (x + 1 <= 7 && y + 1 <= 7) doska[x + 1][y + 1] = 1;

        i += 2;
    }

    int k = 0;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (doska[i][j] == 0) k++;

    printf("%d\n", k);

    return 0;
}

