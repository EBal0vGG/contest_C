#include <stdio.h>

#define ALPH_LEN 26
int main(void)
{
    int N;  // сдвиг шифра
    scanf("%d", &N);

    char symb;
    do
    {
        scanf("%c", &symb);
        // вывод пробела без изменений
        if (symb == ' ')
            printf(" ");
        // вывод букв от A до Z (заглавные)
        else if (symb >= 'A' && symb <= 'Z')
            printf("%c", (symb - 'A' + N) % ALPH_LEN + 'A');
        // вывод букв от a до z (строчные)
        else if (symb >= 'a' && symb <= 'z')
            printf("%c", (symb - 'a' + N) % ALPH_LEN + 'a');

    }
    while (symb != '.');
    printf(".\n");

    return 0;
}